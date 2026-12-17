// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

// Code generated. DO NOT EDIT.
#ifndef ACCELBYTE_PLATFORM_H_
#define ACCELBYTE_PLATFORM_H_

#include "FulfillmentScriptResource.h"
#include "ItemsResource.h"
#include "CampaignsResource.h"
#include "StoresResource.h"
#include "PluginConfigResource.h"
#include "CategoriesResource.h"
#include "CampaignCodesResource.h"
#include "CurrenciesResource.h"
#include "DlcConfigResource.h"
#include "EntitlementsResource.h"
#include "FulfillmentsResource.h"
#include "ClawbackResource.h"
#include "IapAppleResource.h"
#include "IapEpicgamesResource.h"
#include "IapGoogleResource.h"
#include "IapResource.h"
#include "IapOculusResource.h"
#include "IapSubscriptionsResource.h"
#include "IapPlaystationResource.h"
#include "IapSteamResource.h"
#include "IapTwitchResource.h"
#include "IapXboxResource.h"
#include "IapNotificationsResource.h"
#include "InvoicesResource.h"
#include "KeyGroupsResource.h"
#include "OrdersResource.h"
#include "PaymentConfigResource.h"
#include "PaymentResource.h"
#include "PaymentsResource.h"
#include "WalletsResource.h"
#include "RevocationsResource.h"
#include "RewardsResource.h"
#include "SectionsResource.h"
#include "CatalogChangesResource.h"
#include "SubscriptionsResource.h"
#include "TicketsResource.h"
#include "TradesResource.h"
#include "PlatformAchievementsResource.h"
#include "DlcRecordsResource.h"
#include "PlatformClosureResource.h"
#include "PlatformSessionsResource.h"
#include "ViewsResource.h"
#include "PaymentStationResource.h"
#include "PaymentAccountsResource.h"
#include <accelbyte/SDK/Interfaces/IAccelByteInstance.h>

namespace accelbyte::platform {

// ---------------------------------------------------------------------------
// PlatformAdminAccessor — entry point for all admin-scoped operations.
// ---------------------------------------------------------------------------
class PlatformAdminAccessor {
public:
    explicit PlatformAdminAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PlatformAdminAccessor(PlatformAdminAccessor const&) = delete;
    PlatformAdminAccessor(PlatformAdminAccessor&&) = default;
    auto operator=(PlatformAdminAccessor const&) -> PlatformAdminAccessor& = delete;
    auto operator=(PlatformAdminAccessor&&) -> PlatformAdminAccessor& = default;
    ~PlatformAdminAccessor() = default;

    [[nodiscard]] auto fulfillment_script() -> admin::FulfillmentScriptResource { return admin::FulfillmentScriptResource(sdk_); }
    [[nodiscard]] auto items() -> admin::ItemsResource { return admin::ItemsResource(sdk_); }
    [[nodiscard]] auto campaigns() -> admin::CampaignsResource { return admin::CampaignsResource(sdk_); }
    [[nodiscard]] auto stores() -> admin::StoresResource { return admin::StoresResource(sdk_); }
    [[nodiscard]] auto plugin_config() -> admin::PluginConfigResource { return admin::PluginConfigResource(sdk_); }
    [[nodiscard]] auto categories() -> admin::CategoriesResource { return admin::CategoriesResource(sdk_); }
    [[nodiscard]] auto campaign_codes() -> admin::CampaignCodesResource { return admin::CampaignCodesResource(sdk_); }
    [[nodiscard]] auto currencies() -> admin::CurrenciesResource { return admin::CurrenciesResource(sdk_); }
    [[nodiscard]] auto dlc_config() -> admin::DlcConfigResource { return admin::DlcConfigResource(sdk_); }
    [[nodiscard]] auto entitlements() -> admin::EntitlementsResource { return admin::EntitlementsResource(sdk_); }
    [[nodiscard]] auto fulfillments() -> admin::FulfillmentsResource { return admin::FulfillmentsResource(sdk_); }
    [[nodiscard]] auto clawback() -> admin::ClawbackResource { return admin::ClawbackResource(sdk_); }
    [[nodiscard]] auto iap_apple() -> admin::IapAppleResource { return admin::IapAppleResource(sdk_); }
    [[nodiscard]] auto iap_epicgames() -> admin::IapEpicgamesResource { return admin::IapEpicgamesResource(sdk_); }
    [[nodiscard]] auto iap_google() -> admin::IapGoogleResource { return admin::IapGoogleResource(sdk_); }
    [[nodiscard]] auto iap() -> admin::IapResource { return admin::IapResource(sdk_); }
    [[nodiscard]] auto iap_oculus() -> admin::IapOculusResource { return admin::IapOculusResource(sdk_); }
    [[nodiscard]] auto iap_subscriptions() -> admin::IapSubscriptionsResource { return admin::IapSubscriptionsResource(sdk_); }
    [[nodiscard]] auto iap_playstation() -> admin::IapPlaystationResource { return admin::IapPlaystationResource(sdk_); }
    [[nodiscard]] auto iap_steam() -> admin::IapSteamResource { return admin::IapSteamResource(sdk_); }
    [[nodiscard]] auto iap_twitch() -> admin::IapTwitchResource { return admin::IapTwitchResource(sdk_); }
    [[nodiscard]] auto iap_xbox() -> admin::IapXboxResource { return admin::IapXboxResource(sdk_); }
    [[nodiscard]] auto iap_notifications() -> admin::IapNotificationsResource { return admin::IapNotificationsResource(sdk_); }
    [[nodiscard]] auto invoices() -> admin::InvoicesResource { return admin::InvoicesResource(sdk_); }
    [[nodiscard]] auto key_groups() -> admin::KeyGroupsResource { return admin::KeyGroupsResource(sdk_); }
    [[nodiscard]] auto orders() -> admin::OrdersResource { return admin::OrdersResource(sdk_); }
    [[nodiscard]] auto payment_config() -> admin::PaymentConfigResource { return admin::PaymentConfigResource(sdk_); }
    [[nodiscard]] auto payment() -> admin::PaymentResource { return admin::PaymentResource(sdk_); }
    [[nodiscard]] auto payments() -> admin::PaymentsResource { return admin::PaymentsResource(sdk_); }
    [[nodiscard]] auto wallets() -> admin::WalletsResource { return admin::WalletsResource(sdk_); }
    [[nodiscard]] auto revocations() -> admin::RevocationsResource { return admin::RevocationsResource(sdk_); }
    [[nodiscard]] auto rewards() -> admin::RewardsResource { return admin::RewardsResource(sdk_); }
    [[nodiscard]] auto sections() -> admin::SectionsResource { return admin::SectionsResource(sdk_); }
    [[nodiscard]] auto catalog_changes() -> admin::CatalogChangesResource { return admin::CatalogChangesResource(sdk_); }
    [[nodiscard]] auto subscriptions() -> admin::SubscriptionsResource { return admin::SubscriptionsResource(sdk_); }
    [[nodiscard]] auto tickets() -> admin::TicketsResource { return admin::TicketsResource(sdk_); }
    [[nodiscard]] auto trades() -> admin::TradesResource { return admin::TradesResource(sdk_); }
    [[nodiscard]] auto platform_achievements() -> admin::PlatformAchievementsResource { return admin::PlatformAchievementsResource(sdk_); }
    [[nodiscard]] auto dlc_records() -> admin::DlcRecordsResource { return admin::DlcRecordsResource(sdk_); }
    [[nodiscard]] auto platform_closure() -> admin::PlatformClosureResource { return admin::PlatformClosureResource(sdk_); }
    [[nodiscard]] auto platform_sessions() -> admin::PlatformSessionsResource { return admin::PlatformSessionsResource(sdk_); }
    [[nodiscard]] auto views() -> admin::ViewsResource { return admin::ViewsResource(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// ---------------------------------------------------------------------------
// PlatformAccessor — top-level entry point for Platform service.
// Usage:
//   sdk->platform().[resource]().[method](req, on_success, on_error)         // public
//   sdk->platform().admin().[resource]().[method](req, on_success, on_error)  // admin
// ---------------------------------------------------------------------------
class PlatformAccessor {
public:
    explicit PlatformAccessor(IAccelByteInstance* sdk) : sdk_(sdk) {}

    PlatformAccessor(PlatformAccessor const&) = delete;
    PlatformAccessor(PlatformAccessor&&) = default;
    auto operator=(PlatformAccessor const&) -> PlatformAccessor& = delete;
    auto operator=(PlatformAccessor&&) -> PlatformAccessor& = default;
    ~PlatformAccessor() = default;

    [[nodiscard]] auto items() -> ItemsResource { return ItemsResource(sdk_); }
    [[nodiscard]] auto stores() -> StoresResource { return StoresResource(sdk_); }
    [[nodiscard]] auto categories() -> CategoriesResource { return CategoriesResource(sdk_); }
    [[nodiscard]] auto currencies() -> CurrenciesResource { return CurrenciesResource(sdk_); }
    [[nodiscard]] auto dlc_config() -> DlcConfigResource { return DlcConfigResource(sdk_); }
    [[nodiscard]] auto entitlements() -> EntitlementsResource { return EntitlementsResource(sdk_); }
    [[nodiscard]] auto fulfillments() -> FulfillmentsResource { return FulfillmentsResource(sdk_); }
    [[nodiscard]] auto iap_apple() -> IapAppleResource { return IapAppleResource(sdk_); }
    [[nodiscard]] auto iap_epicgames() -> IapEpicgamesResource { return IapEpicgamesResource(sdk_); }
    [[nodiscard]] auto iap_google() -> IapGoogleResource { return IapGoogleResource(sdk_); }
    [[nodiscard]] auto iap() -> IapResource { return IapResource(sdk_); }
    [[nodiscard]] auto iap_oculus() -> IapOculusResource { return IapOculusResource(sdk_); }
    [[nodiscard]] auto iap_subscriptions() -> IapSubscriptionsResource { return IapSubscriptionsResource(sdk_); }
    [[nodiscard]] auto iap_playstation() -> IapPlaystationResource { return IapPlaystationResource(sdk_); }
    [[nodiscard]] auto iap_steam() -> IapSteamResource { return IapSteamResource(sdk_); }
    [[nodiscard]] auto iap_twitch() -> IapTwitchResource { return IapTwitchResource(sdk_); }
    [[nodiscard]] auto iap_xbox() -> IapXboxResource { return IapXboxResource(sdk_); }
    [[nodiscard]] auto orders() -> OrdersResource { return OrdersResource(sdk_); }
    [[nodiscard]] auto wallets() -> WalletsResource { return WalletsResource(sdk_); }
    [[nodiscard]] auto rewards() -> RewardsResource { return RewardsResource(sdk_); }
    [[nodiscard]] auto sections() -> SectionsResource { return SectionsResource(sdk_); }
    [[nodiscard]] auto subscriptions() -> SubscriptionsResource { return SubscriptionsResource(sdk_); }
    [[nodiscard]] auto dlc_records() -> DlcRecordsResource { return DlcRecordsResource(sdk_); }
    [[nodiscard]] auto views() -> ViewsResource { return ViewsResource(sdk_); }
    [[nodiscard]] auto payment_station() -> PaymentStationResource { return PaymentStationResource(sdk_); }
    [[nodiscard]] auto payment_accounts() -> PaymentAccountsResource { return PaymentAccountsResource(sdk_); }

    [[nodiscard]] auto admin() -> PlatformAdminAccessor { return PlatformAdminAccessor(sdk_); }

private:
    IAccelByteInstance* sdk_{nullptr};
};

// Convenience aliases — use Platform / PlatformAdmin instead of the verbose Accessor names.
using Platform = PlatformAccessor;
using PlatformAdmin = PlatformAdminAccessor;

} // namespace accelbyte::platform

#endif // !ACCELBYTE_PLATFORM_H_