#include "ll/api/modSettings/ModSettingsGroup.h"
#include "ll/api/modSettings/ModSettingsManager.h"
#include "ll/api/service/TargetedBedrock.h"
#include "mc/client/game/ClientInstance.h"


#include <memory>
#include <vector>

namespace ll::mod_settings {

struct ModSettingsGroup::Impl {
    std::string                               id;
    std::string                               modName;
    std::vector<std::shared_ptr<ModSettings>> settingses;

    Impl(std::string id, std::string modName) : id(std::move(id)), modName(std::move(modName)) {}
};

ModSettingsGroup::ModSettingsGroup(std::string id, std::string modName)
: impl(std::make_unique<Impl>(Impl{std::move(id), std::move(modName)})) {}

ModSettingsGroup::~ModSettingsGroup() = default;

std::shared_ptr<ModSettingsGroup> ModSettingsGroup::create(std::string id, std::string modName) {
    return std::shared_ptr<ModSettingsGroup>(new ModSettingsGroup(std::move(id), std::move(modName)));
}

std::string ModSettingsGroup::groupId() { return impl->id; }

std::string ModSettingsGroup::settingsId(ModSettings const& settings) { return impl->id + "." + settings.getName(); }

std::vector<std::shared_ptr<ModSettings>>& ModSettingsGroup::getSettingses() { return impl->settingses; }

std::unique_ptr<Settings::ComponentVariant> ModSettingsGroup::buildTabComponent() {
    return Settings::makeComponent<Settings::GroupInfoComponent>(groupId(), impl->modName, std::nullopt);
}

Settings::ComponentList ModSettingsGroup::buildGroupInfoComponents() {
    auto                    guard = ModSettingsManager::getInstance().lock();
    Settings::ComponentList components;
    for (auto& modSettings : impl->settingses) {
        components.emplace_back(
            Settings::makeComponent<Settings::GroupInfoComponent>(
                settingsId(*modSettings),
                modSettings->getName(),
                std::nullopt
            )
        );
    }
    return components;
}

std::vector<Settings::ComponentList> ModSettingsGroup::build() {
    auto                                 guard = ModSettingsManager::getInstance().lock();
    std::vector<Settings::ComponentList> result;
    for (auto& settings : impl->settingses) {
        result.emplace_back(settings->build());
    }
    return result;
}

void ModSettingsGroup::registerToRegistry(Settings::Registry& registry) {
    registry.mSettingsFactories->try_emplace(groupId(), [this] { return buildGroupInfoComponents(); });
    // registry.mSettingsMap->try_emplace(getGroupId(), buildGroupInfoComponents());

    for (auto& settings : impl->settingses) {
        registry.mSettingsFactories->try_emplace(settingsId(*settings), [settings] { return settings->build(); });
        // registry.mSettingsMap->try_emplace(getSettingsId(*settings), settings->build());
    }
}

// 注册表写操作派发到客户端主线程执行（mod 可能在任意线程调用）
void ModSettingsGroup::onModSettingsAdded(std::shared_ptr<ModSettings>& settings) {
    ModSettingsManager::runOnClientThread([this, settings] {
        auto client = service::getClientInstance();
        if (!client) return;
        auto iregistry = client->getSettingsRegistry();
        if (!iregistry) return;
        auto& registry = static_cast<Settings::Registry&>(*iregistry);
        bool  appended = false;
        {
            auto guard = ModSettingsManager::getInstance().lock();
            registry.mSettingsFactories->try_emplace(groupId(), [this] { return buildGroupInfoComponents(); });
            registry.mSettingsFactories->try_emplace(settingsId(*settings), [settings] { return settings->build(); });
            if (auto it = registry.mSettingsMap->find(groupId()); it != registry.mSettingsMap->end()) {
                it->second.emplace_back(
                    Settings::makeComponent<Settings::GroupInfoComponent>(
                        settingsId(*settings),
                        settings->getName(),
                        std::nullopt
                    )
                );
                appended = true;
            }
        }
        if (appended) registry.refresh(groupId());
    });
}

} // namespace ll::mod_settings