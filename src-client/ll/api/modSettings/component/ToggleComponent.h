#pragma once

#include "ll/api/modSettings/component/SettingsComponentBase.h"
#include <memory>


namespace ll::mod_settings {

class ToggleComponent : public SettingsComponentBase {
    struct Impl;
    class ToggleDataProvider;

    std::shared_ptr<Impl> impl;

    std::unique_ptr<Settings::ComponentVariant> makeComponent() override;

public:
    ToggleComponent(
        std::string                key,
        std::string                displayName,
        bool                       value,
        std::function<void(bool)>  onChange,
        std::optional<std::string> description = std::nullopt,
        Settings::ComponentState   type        = Settings::ComponentState::Enabled
    );

    ~ToggleComponent();
};

} // namespace ll::mod_settings