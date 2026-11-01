#pragma once

#include <mutex>

#include "ll/api/mod/Mod.h"
#include "ll/api/modSettings/ModSettings.h"
#include "ll/api/modSettings/ModSettingsGroup.h"
#include "mc/client/settings/IRegistry.h"


namespace ll::mod_settings {

class ModSettingsManager {
    friend class ModSettings;
    friend class ModSettingsGroup;

    struct Impl;
    std::unique_ptr<Impl> impl;

    ModSettingsManager();

    [[nodiscard]] std::unique_lock<std::recursive_mutex> lock() const;

    static void runOnClientThread(std::function<void()> fn);

    void insertModsTab(Settings::ComponentList& tabs);

    void onRegistryBuild(std::shared_ptr<Settings::IRegistry>& iregistry);

    void onGroupAdded(std::shared_ptr<ModSettingsGroup>& group);

public:
    ModSettingsManager(ModSettingsManager&&)            = delete;
    ModSettingsManager& operator=(ModSettingsManager&&) = delete;

    LLNDAPI static ModSettingsManager& getInstance();

    static std::shared_ptr<mod_settings::ModSettings> getOrCreateSettings(std::string const& name);

    static std::shared_ptr<mod_settings::ModSettingsGroup> getOrCreateSettingsGroup(std::string const& name);
};

} // namespace ll::mod_settings