#include "ll/api/modSettings/ModSettings.h"
#include "ll/api/modSettings/ModSettingsManager.h"
#include "ll/api/modSettings/component/SettingsComponentBase.h"
#include "ll/api/modSettings/component/ToggleComponent.h"
#include "ll/api/service/TargetedBedrock.h"

#include "mc/client/game/ClientInstance.h"
#include "mc/client/settings/Registry.h"

#include <memory>
#include <vector>

namespace ll::mod_settings {

struct ModSettings::Impl {
    std::string                                         name;
    std::string                                         groupId;
    std::vector<std::shared_ptr<SettingsComponentBase>> components;

    Impl(std::string name, std::string groupId) : name(std::move(name)), groupId(std::move(groupId)) {}
};

ModSettings::ModSettings(std::string name, std::string groupId)
: impl(std::make_unique<Impl>(std::move(name), std::move(groupId))) {}

std::shared_ptr<ModSettings> ModSettings::create(std::string name, std::string groupId) {
    return std::shared_ptr<ModSettings>(new ModSettings(std::move(name), std::move(groupId)));
}

Settings::ComponentList ModSettings::build() {
    auto                    guard = ModSettingsManager::getInstance().lock();
    Settings::ComponentList components;
    for (auto& component : impl->components) {
        if (auto built = component->makeComponent()) {
            components.emplace_back(std::move(built));
        }
    }
    return components;
}

std::string const& ModSettings::getName() const { return impl->name; }

ModSettings::~ModSettings() = default;

// 注册表写操作派发到客户端主线程执行（mod 可能在任意线程调用）
void ModSettings::onComponentAdded(std::shared_ptr<SettingsComponentBase>& component) {
    if (impl->groupId.empty()) return;
    ModSettingsManager::runOnClientThread([this, component] {
        auto client = service::getClientInstance();
        if (!client) return;
        auto iregistry = client->getSettingsRegistry();
        if (!iregistry) return;
        auto& registry = static_cast<Settings::Registry&>(*iregistry);
        auto  pageId   = impl->groupId + "." + impl->name;
        bool  appended = false;
        {
            auto  guard        = ModSettingsManager::getInstance().lock();
            auto& materialized = registry.mSettingsMap.get();
            if (auto it = materialized.find(pageId); it != materialized.end()) {
                if (auto built = component->makeComponent(); built) {
                    it->second.emplace_back(std::move(built));
                    appended = true;
                }
            }
        }
        if (appended) registry.refresh(pageId);
    });
}

ModSettings& ModSettings::addComponent(std::shared_ptr<SettingsComponentBase> component) {
    auto  guard = ModSettingsManager::getInstance().lock();
    auto& added = impl->components.emplace_back(std::move(component));
    onComponentAdded(added);
    return *this;
}

ModSettings& ModSettings::addToggleComponent(
    std::string                key,
    std::string                displayName,
    bool                       value,
    std::function<void(bool)>  onChange,
    std::optional<std::string> description,
    Settings::ComponentState   type
) {
    return addComponent(
        std::make_shared<ToggleComponent>(
            std::move(key),
            std::move(displayName),
            value,
            std::move(onChange),
            std::move(description),
            type
        )
    );
}

} // namespace ll::mod_settings