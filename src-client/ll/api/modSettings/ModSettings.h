#pragma once

#include <memory>

#include "ll/api/modSettings/component/SettingsComponentBase.h"
#include "mc/client/settings/ComponentVariant.h"


namespace ll::mod_settings {

class ModSettings {
    friend class ModSettingsManager;
    friend class ModSettingsGroup;

    struct Impl;
    std::unique_ptr<Impl> impl;

    ModSettings(std::string name, std::string groupId);

    static std::shared_ptr<ModSettings> create(std::string name, std::string groupId);

    Settings::ComponentList build();

    void onComponentAdded(std::shared_ptr<SettingsComponentBase>& component);

public:
    ~ModSettings();

    ModSettings(ModSettings&&)            = delete;
    ModSettings& operator=(ModSettings&&) = delete;

    LLNDAPI std::string const& getName() const;

    LLAPI ModSettings& addComponent(std::shared_ptr<SettingsComponentBase> component);

    LLAPI ModSettings& addToggleComponent(
        std::string                key,
        std::string                displayName,
        bool                       value,
        std::function<void(bool)>  onChange,
        std::optional<std::string> description = std::nullopt,
        Settings::ComponentState   type        = Settings::ComponentState::Enabled
    );
};

} // namespace ll::mod_settings