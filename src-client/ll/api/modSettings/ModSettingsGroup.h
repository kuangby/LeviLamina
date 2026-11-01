#pragma once

#include "ll/api/modSettings/ModSettings.h"
#include "mc/client/settings/ComponentVariant.h"
#include "mc/client/settings/Registry.h"


namespace ll::mod_settings {

class ModSettingsGroup {
    friend ModSettingsManager;

    struct Impl;
    std::unique_ptr<Impl> impl;

    ModSettingsGroup(std::string id, std::string name);

    static std::shared_ptr<ModSettingsGroup> create(std::string id, std::string name);

    std::string groupId();

    std::string settingsId(ModSettings const& settings);

    std::vector<std::shared_ptr<ModSettings>>& getSettingses();

    std::unique_ptr<Settings::ComponentVariant> buildTabComponent();

    Settings::ComponentList buildGroupInfoComponents();

    std::vector<Settings::ComponentList> build();

    void registerToRegistry(Settings::Registry& registry);

    void onModSettingsAdded(std::shared_ptr<ModSettings>& settings);

public:
    ~ModSettingsGroup();

    ModSettingsGroup(ModSettingsGroup&&)            = delete;
    ModSettingsGroup& operator=(ModSettingsGroup&&) = delete;

    ModSettings& addSettings(std::string name);
};

} // namespace ll::mod_settings