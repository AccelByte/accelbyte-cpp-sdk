// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// lobby_ws: the managed Lobby WebSocket (accelbyte::wrappers::Ws) against a live AGS environment.
//
//   1. log in a throw-away test user (a Lobby connection needs a user token)
//   2. wrappers::Ws::lobby() gives a Lobby service over a reconnecting connection
//   3. register the reconnect hooks: attempt, reconnected, gave up, massive outage
//   4. subscribe to a notification (ConnectNotif, sent by the server once the socket is up)
//   5. connect, then read the state with get_state() / is_connected()
//   6. send one request (friends status) and read its response
//   7. disconnect, then delete the test user
//
// The wrapper adds to the generated Lobby service: reconnect with backoff and a fresh token, the
// heartbeat, and the hooks below. connect() is always explicit: nothing reconnects after disconnect().
//
// Setup: copy examples/config.example.json to config.json and fill it in (config.json is git-ignored,
// never commit it). Run from the folder that holds config.json, or pass its path as the first argument,
// or set ACCELBYTE_EXAMPLE_CONFIG. Needs: base_url, namespace, client_id, admin_client_id and
// admin_client_secret (the admin creates and deletes the test user).
//
// Tokens are secrets: this program never prints them.

#include "ExampleConfig.h"
#include "ExampleUser.h"

#include <accelbyte/SDK/Types/WSMessage.h>
#include <accelbyte/services/Lobby/lobby_ws_service.h>
#include <accelbyte/wrappers/iam/Iam.h>
#include <accelbyte/wrappers/ws/ManagedWs.h>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <memory>
#include <string>
#include <thread>

using namespace accelbyte;
using accelbyte::examples::ExampleConfig;

static auto state_name(WSState const state) -> char const*
{
    switch (state) {
        case WSState::Disconnected: return "Disconnected";
        case WSState::Connecting:   return "Connecting";
        case WSState::Connected:    return "Connected";
        case WSState::Closing:      return "Closing";
    }
    return "Unknown";
}

// Polls until the flag is set or the timeout runs out. Notifications arrive on the connection's thread,
// so the main thread waits on an atomic flag.
static auto wait_for_flag(std::atomic<bool> const& flag, std::chrono::milliseconds const timeout) -> bool
{
    auto const deadline = std::chrono::steady_clock::now() + timeout;
    while (!flag.load()) {
        if (std::chrono::steady_clock::now() >= deadline) {
            return false;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds{50});
    }
    return true;
}

// Steps 2 to 6, with the user already logged in on user_sdk. Returns true when all of them worked.
static auto run_lobby(AccelByteInstance& user_sdk) -> bool
{
    // Step 2: one wrappers::Ws per AccelByteInstance. Keep it alive as long as you use its services,
    // and destroy it before the instance. lobby() creates the service on first call (it has a default
    // reconnect policy; pass a WsReconnectPolicy to change it) and returns the same one afterwards.
    wrappers::Ws ws{&user_sdk};
    auto& lobby = ws.lobby();

    // Step 3: reconnect hooks. They run on the connection's thread, so keep them short. They fire only
    // when the connection drops by itself (network loss, server restart), which this short demo will not
    // trigger; they are registered to show where your game reacts to it.
    lobby.set_on_reconnect_attempt([](WsReconnectAttempt const& attempt) {
        std::printf("[hook] reconnect attempt %d, waiting %lld ms\n",
            attempt.attempt, static_cast<long long>(attempt.next_delay.count()));
    });
    lobby.set_on_reconnected([]() {
        std::printf("[hook] reconnected (re-subscribe or refresh your state here)\n");
    });
    lobby.set_on_gave_up([]() {
        std::printf("[hook] gave up reconnecting; call connect() again to retry\n");
    });
    lobby.set_on_massive_outage([](std::chrono::milliseconds const down_for) {
        std::printf("[hook] massive outage: down for %lld ms\n", static_cast<long long>(down_for.count()));
    });

    // Step 4: subscribe to a notification. lobby.service() is the generated LobbyWsService, so all its
    // on_*_notif buses are available. subscribe() returns a handle: the subscription lives until the
    // handle is destroyed. Each event is an Expected<Notif, WsError>: check has_value().
    std::atomic<bool> got_connect_notif{false};
    std::atomic<bool> connect_notif_ok{false};
    auto const subscription = lobby.service().on_connect_notif.subscribe(
        [&](Expected<lobby::ConnectNotif, WsError> const& event) {
            connect_notif_ok.store(event.has_value() && event.value().lobby_session_id.has_value());
            got_connect_notif.store(true);
        });

    // Step 5: connect. get_state() is the raw state; is_connected() is the same as
    // get_state() == WSState::Connected. connect() returns at once: the handshake runs in the
    // background, so wait for the ConnectNotif.
    std::printf("5. state before connect: %s\n", state_name(lobby.get_state()));
    lobby.connect();
    bool const notified = wait_for_flag(got_connect_notif, std::chrono::seconds{10});
    std::printf("   ConnectNotif received: %s (with a lobby session id: %s)\n",
        notified ? "yes" : "no (timed out)", connect_notif_ok.load() ? "yes" : "no");
    std::printf("   state after connect: %s, is_connected=%s\n",
        state_name(lobby.get_state()), lobby.is_connected() ? "true" : "false");

    bool ok = notified && connect_notif_ok.load() && lobby.is_connected();

    // Step 6: one request. send_* returns a std::future of the response; code 0 means success. A
    // request needs a live connection.
    if (lobby.is_connected()) {
        std::printf("6. request: friends status\n");
        auto const status = lobby.service().send_friends_status().get();
        std::printf("   response code %d, friends listed: %zu\n", static_cast<int>(status.code),
            status.friends_id.has_value() ? status.friends_id.value().size() : static_cast<std::size_t>(0));
        ok = ok && status.code == 0;
    }

    // Step 7 (disconnect): closes the connection and stops reconnecting. Safe to call twice.
    std::printf("7. disconnect\n");
    lobby.disconnect();
    // The close is asynchronous: give it a moment, then report the state.
    std::this_thread::sleep_for(std::chrono::milliseconds{300});
    std::printf("   state after disconnect: %s, is_connected=%s\n",
        state_name(lobby.get_state()), lobby.is_connected() ? "true" : "false");
    return ok;
}

auto main(int argc, char** argv) -> int
{
    auto const cfg = ExampleConfig::load(argc, argv);
    if (!cfg.has_value()) {
        return 1;
    }

    auto admin_sdk = examples::make_instance(cfg.value(), cfg->admin_client_id, cfg->admin_client_secret);
    auto user_sdk  = examples::make_instance(cfg.value(), cfg->client_id, cfg->client_secret);
    auto const run_id = examples::make_run_id();

    // Step 1: the admin creates a test user and the user logs in. Both logins go through the IAM
    // wrapper, which stores the token the Lobby connection then sends. See iam/user_lifecycle.cpp for
    // these steps spelled out.
    std::printf("1. log in the admin, create and log in a throw-away test user\n");
    std::string user_id;
    bool ok = false;
    auto admin_login = admin_sdk->get<wrappers::Iam>().oauth2().login_client_credentials().get();
    if (!admin_login.has_value()) {
        examples::print_error("admin login", admin_login.error());
    } else {
        user_id = examples::create_example_user(*admin_sdk, run_id);
        if (!user_id.empty()) {
            auto user_login = user_sdk->get<wrappers::Iam>().oauth2()
                .login_with_password(examples::example_user_email(run_id), examples::k_example_user_password).get();
            if (!user_login.has_value()) {
                examples::print_error("user login", user_login.error());
            } else {
                std::printf("   user %s logged in\n", user_id.c_str());
                ok = run_lobby(*user_sdk);
            }
        }
    }

    // Clean-up, unconditionally: log the user out, delete the test user.
    auto logout = user_sdk->get<wrappers::Iam>().oauth2().logout().get();
    (void)logout;
    examples::delete_example_user(*admin_sdk, user_id);

    std::printf(ok ? "\ndone\n" : "\nfailed\n");
    return ok ? 0 : 1;
}
