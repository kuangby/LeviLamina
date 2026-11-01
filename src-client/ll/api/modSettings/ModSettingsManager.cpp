#include "ll/api/modSettings/ModSettingsManager.h"
#include "ll/api/memory/Hook.h"
#include "ll/api/mod/Mod.h"
#include "ll/api/modSettings/ModSettings.h"
#include "ll/api/modSettings/ModSettingsGroup.h"
#include "ll/api/service/TargetedBedrock.h"
#include "ll/core/LeviLamina.h"


#include "mc/client/game/ClientInstance.h"
#include "mc/client/settings/RegistryBuilder.h"
#include "mc/deps/application/AppPlatform.h"
#include "mc/deps/core/threading/Threading.h"
#include "mc/platform/threading/AssignedThread.h"
#include <memory>
#include <vector>


namespace ll::mod_settings {

namespace {

constexpr std::string_view kModsTabId    = "ll-mods";
constexpr std::string_view kTabsGroupKey = "settings-tabs-groups";

} // namespace

struct ModSettingsManager::Impl {
    struct Hook;
    static memory::HookRegistrar<Hook> hookRegister;

    std::recursive_mutex                                          mutex;
    std::shared_ptr<::Settings::RegistryBuilder::IBuilderContext> builderContext;

    // std::unordered_map<std::string, ModSettings>      modSettingses;
    // std::unordered_map<std::string, ModSettingsGroup> modSettingsGroups;
    std::vector<std::shared_ptr<ModSettingsGroup>> modSettingsGroups;

    Impl() {
        modSettingsGroups.push_back(ModSettingsGroup::create(std::string{kModsTabId}, "Mods"));
        static memory::HookRegistrar<Hook> hookRegister{};
    }
};

std::unique_lock<std::recursive_mutex> ModSettingsManager::lock() const { return std::unique_lock{impl->mutex}; }

ModSettingsManager::ModSettingsManager() : impl(std::make_unique<Impl>()) {}

ModSettingsManager& ModSettingsManager::getInstance() {
    static ModSettingsManager instance;
    return instance;
}

void ModSettingsManager::runOnClientThread(std::function<void()> fn) {
    if (::Bedrock::Threading::getMainThread().isOnThread()) {
        fn();
        return;
    }
    if (auto platform = service::getAppPlatform()) {
        platform->getMainThreadQueue().enqueue(std::move(fn));
    } else {
        getLogger().warn("ModSettingsManager::runOnClientThread: AppPlatform unavailable, task dropped");
    }
}

LL_STATIC_HOOK(
    ModSettingsManager::Impl::Hook,
    ll::memory::HookPriority::Normal,
    &Settings::RegistryBuilder::buildDefaultSettingsRegistry,
    std::shared_ptr<Settings::IRegistry>,
    std::shared_ptr<Settings::RegistryBuilder::IBuilderContext> context
) {
    auto& manager = ModSettingsManager::getInstance();
    {
        std::lock_guard lock{manager.impl->mutex};
        manager.impl->builderContext = context;
    }
    auto result = origin(std::move(context));
    if (result) manager.onRegistryBuild(result);
    return result;
}

void ModSettingsManager::insertModsTab(Settings::ComponentList& tabs) {
    auto                                                     guard = lock();
    std::vector<std::unique_ptr<Settings::ComponentVariant>> components;
    for (auto& modSettingsGroup : impl->modSettingsGroups) {
        components.emplace_back(modSettingsGroup->buildTabComponent());
    }
    for (auto anchor : {"settings-game-group", "settings-realms-group", "settings-core-group"}) {
        for (size_t i = 0; i < tabs.size(); ++i) {
            auto const& tabId = std::visit([](auto const& c) -> std::string const& { return c.mId.get(); }, *tabs[i]);
            if (tabId == anchor) {
                tabs.insert(
                    tabs.begin() + static_cast<ptrdiff_t>(i) + 1,
                    std::make_move_iterator(components.begin()),
                    std::make_move_iterator(components.end())
                );
                return;
            }
        }
    }
    tabs.insert(tabs.begin(), std::make_move_iterator(components.begin()), std::make_move_iterator(components.end()));
}

void ModSettingsManager::onRegistryBuild(std::shared_ptr<Settings::IRegistry>& iregistry) {
    runOnClientThread([this, iregistry] {
        auto  guard    = lock();
        auto& registry = static_cast<Settings::Registry&>(*iregistry);

        if (auto it = registry.mSettingsFactories->find(std::string{kTabsGroupKey});
            it != registry.mSettingsFactories->end()) {
            Settings::Registry::SettingsFactory oldFactory = std::move(it->second);
            it->second                                     = [oldFactory = std::move(oldFactory), this]() mutable {
                auto components = oldFactory();
                insertModsTab(components);
                return components;
            };
        }
        // if (auto it = registry.mSettingsMap->find(std::string{kTabsGroupKey}); it != registry.mSettingsMap->end()) {
        //     insertModsTab(it->second);
        // }
        for (auto& modSettingsGroup : impl->modSettingsGroups) modSettingsGroup->registerToRegistry(registry);
    });
}

void ModSettingsManager::onGroupAdded(std::shared_ptr<ModSettingsGroup>& group) {
    runOnClientThread([this, group] {
        auto client = service::getClientInstance();
        if (!client) return;
        auto iregistry = client->getSettingsRegistry();
        if (!iregistry) return;
        auto& registry = static_cast<Settings::Registry&>(*iregistry);
        if (auto it = registry.mSettingsMap->find(std::string{kTabsGroupKey}); it != registry.mSettingsMap->end()) {
            auto conponent = group->buildTabComponent();
            for (auto anchor : {"settings-game-group", "settings-realms-group", "settings-core-group"}) {
                for (size_t i = 0; i < it->second.size(); ++i) {
                    auto const& tabId =
                        std::visit([](auto const& c) -> std::string const& { return c.mId.get(); }, *it->second[i]);
                    if (tabId == anchor) {
                        it->second.insert(it->second.begin() + static_cast<ptrdiff_t>(i) + 1, std::move(conponent));
                        registry.refresh(kTabsGroupKey);
                        return;
                    }
                }
            }
            it->second.insert(it->second.begin(), std::move(conponent));
            registry.refresh(kTabsGroupKey);
        }
    });
}

std::shared_ptr<mod_settings::ModSettings> ModSettingsManager::getOrCreateSettings(std::string const& name) {
    auto&           manager = ModSettingsManager::getInstance();
    std::lock_guard lock{manager.impl->mutex};
    auto&           group = manager.impl->modSettingsGroups[0];
    for (auto& settings : group->getSettingses()) {
        if (settings->getName() == name) return settings;
    }
    auto newSettings = ModSettings::create(name, group->groupId());
    group->getSettingses().push_back(newSettings);
    group->onModSettingsAdded(newSettings);
    return newSettings;
}

std::shared_ptr<mod_settings::ModSettingsGroup> ModSettingsManager::getOrCreateSettingsGroup(std::string const& name) {
    auto&           manager = ModSettingsManager::getInstance();
    std::lock_guard lock{manager.impl->mutex};
    auto            size = manager.impl->modSettingsGroups.size();
    for (size_t i = 1; i < size; ++i) {
        if (manager.impl->modSettingsGroups[i]->groupId() == name) return manager.impl->modSettingsGroups[i];
    }
    auto newGroup = ModSettingsGroup::create(name, name);
    manager.impl->modSettingsGroups.push_back(newGroup);
    manager.onGroupAdded(newGroup);
    return newGroup;
}
} // namespace ll::mod_settings

namespace ll::mod {

std::shared_ptr<mod_settings::ModSettings> Mod::getSettings() const {
    return mod_settings::ModSettingsManager::getOrCreateSettings(getName());
}

} // namespace ll::mod