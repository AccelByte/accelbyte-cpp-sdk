# Managed WebSockets

The WebSocket wrapper (`wrappers/ws`, header `<accelbyte/wrappers/ws/ManagedWs.h>`, class `accelbyte::wrappers::Ws`) runs the Lobby, Chat, DSHub and Watchdog WebSocket services over a reconnecting connection.

```cpp
#include <accelbyte/wrappers/ws/ManagedWs.h>

auto& lobby = ws.lobby();   // ws is accelbyte::wrappers::Ws over the instance
```

Each accessor returns a `ManagedWsService<TService>` (`lobby()`, `chat()`, `dshub()`, `watchdog()`). The entry point is `Ws`. The services belong to the `AccelByteInstance`: each is created on the first accessor call, and every later call returns the same one. A reconnect policy passed to an accessor is honoured by that first call only.

What the wrapper adds to the generated service:

- `service()` is the generated service itself, so every notification bus, request method and `with_*` setter is the generated one.
- Reconnect with backoff and a fresh token (`WsResilientConnection`).
- The heartbeat.
- `is_connected()` and the reconnect hooks: `set_on_reconnect_attempt`, `set_on_reconnected`, `set_on_gave_up`, `set_on_massive_outage`.

`connect()` is always explicit: nothing reconnects after `disconnect()`. The service must not outlive the `AccelByteInstance` it was created from.

`dshub()` needs `service().with_server_id(id)` before `connect()`. `watchdog()` needs `service().with_ds_id(id)` before `connect()`. `managed_watchdog()` adds the ready lifecycle over `watchdog()`.

A full Lobby round trip (login, connect, subscribe, request, disconnect) is in [examples/lobby/lobby_ws.cpp](../examples/lobby/lobby_ws.cpp). Login for the WebSocket user is covered in [authentication.md](authentication.md).
