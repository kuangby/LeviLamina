#pragma once

#include "ll/api/base/Macro.h"
#include "mc/client/settings/ComponentVariant.h"

namespace ll::mod_settings {

class SettingsComponentBase {
    friend class ModSettings;

    struct Impl;
    std::unique_ptr<Impl> impl;

    virtual std::unique_ptr<Settings::ComponentVariant> makeComponent() = 0;

public:
    using StateProvider = std::function<Settings::ComponentState(Settings::ComponentState current)>;

    using TextProvider = std::function<std::optional<std::string>()>;

protected:
    std::string const& getId();

    std::string const& getDisplayName();

    std::optional<std::string> const& getDescription();

    StateProvider const& getStateProvider();

    TextProvider const& getNameProvider();

    TextProvider const& getDescriptionProvider();

public:
    SettingsComponentBase(
        std::string                id,
        std::string                displayName,
        std::optional<std::string> description = std::nullopt,
        Settings::ComponentState   type        = Settings::ComponentState::Enabled
    );

    virtual ~SettingsComponentBase();

    LLAPI void setStateProvider(StateProvider provider);

    LLAPI void setNameProvider(TextProvider provider);

    LLAPI void setDescriptionProvider(TextProvider provider);
};

} // namespace ll::mod_settings