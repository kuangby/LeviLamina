#include "ll/api/modSettings/component/SettingsComponentBase.h"

namespace ll::mod_settings {
struct SettingsComponentBase::Impl {
    std::string                id;
    std::string                displayName;
    std::optional<std::string> description;
    Settings::ComponentState   type;

    StateProvider stateProvider;
    TextProvider  nameProvider;
    TextProvider  descriptionProvider;

    Impl(std::string id, std::string displayName, std::optional<std::string> description, Settings::ComponentState type)
    : id(std::move(id)),
      displayName(std::move(displayName)),
      description(std::move(description)),
      type(type) {}
};

SettingsComponentBase::SettingsComponentBase(
    std::string                id,
    std::string                displayName,
    std::optional<std::string> description,
    Settings::ComponentState   type
)
: impl(std::make_unique<Impl>(std::move(id), std::move(displayName), std::move(description), type)) {}

SettingsComponentBase::~SettingsComponentBase() = default;

std::string const& SettingsComponentBase::getId() { return impl->id; }

std::string const& SettingsComponentBase::getDisplayName() { return impl->displayName; }

std::optional<std::string> const& SettingsComponentBase::getDescription() { return impl->description; }

SettingsComponentBase::StateProvider const& SettingsComponentBase::getStateProvider() { return impl->stateProvider; }

SettingsComponentBase::TextProvider const& SettingsComponentBase::getNameProvider() { return impl->nameProvider; }

SettingsComponentBase::TextProvider const& SettingsComponentBase::getDescriptionProvider() {
    return impl->descriptionProvider;
}

void SettingsComponentBase::setStateProvider(StateProvider provider) { impl->stateProvider = std::move(provider); }

void SettingsComponentBase::setNameProvider(TextProvider provider) { impl->nameProvider = std::move(provider); }

void SettingsComponentBase::setDescriptionProvider(TextProvider provider) {
    impl->descriptionProvider = std::move(provider);
}

} // namespace ll::mod_settings