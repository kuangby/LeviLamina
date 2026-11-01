#include "ll/api/modSettings/component/ToggleComponent.h"
#include "mc/client/settings/Builder.h"
#include <memory>

namespace ll::mod_settings {

struct ToggleComponent::Impl {
    bool                      value;
    std::function<void(bool)> onChange;
};

class ToggleComponent::ToggleDataProvider : public ::Settings::IBooleanDataProvider {
    std::weak_ptr<ToggleComponent::Impl> impl;

public:
    explicit ToggleDataProvider(std::shared_ptr<ToggleComponent::Impl> const& impl) : impl(impl) {}

    [[nodiscard]] bool getValue() const override {
        if (auto p = impl.lock()) return p->value;
        return false;
    }

    void setValue(bool value) override {
        auto p = impl.lock();
        if (!p || p->value == value) return;
        p->value = value;
        if (p->onChange) p->onChange(value);
        if (*mListener) (*mListener)();
    }

    bool flush() override { return true; }

    [[nodiscard]] bool canModify() const override { return true; }
};

ToggleComponent::ToggleComponent(
    std::string                key,
    std::string                displayName,
    bool                       value,
    std::function<void(bool)>  onChange,
    std::optional<std::string> description,
    Settings::ComponentState   type
)
: SettingsComponentBase(std::move(key), std::move(displayName), std::move(description), type),
  impl(std::make_shared<Impl>(Impl{value, std::move(onChange)})) {}

ToggleComponent::~ToggleComponent() = default;

std::unique_ptr<Settings::ComponentVariant> ToggleComponent::makeComponent() {
    auto provider = std::make_unique<ToggleDataProvider>(impl);

    Settings::Builder<Settings::BooleanComponent> builder(getId(), getDisplayName());
    builder.mDescription.get() = getDescription();
    builder.mDataProvider      = std::move(provider);

    if (auto& p = getStateProvider()) {
        builder.mOptStateOverrideProvider.get() = [p](Settings::BooleanComponent const&,
                                                      Settings::ComponentState current) { return p(current); };
    }
    if (auto& p = getNameProvider()) {
        builder.mOptNameProvider.get() = [p](Settings::BooleanComponent const&) { return p(); };
    }
    if (auto& p = getDescriptionProvider()) {
        builder.mOptDescriptionProvider.get() = [p](Settings::BooleanComponent const&) { return p(); };
    }

    auto result = builder.build();
    if (!result.has_value() || !result.value()) return nullptr;

    return std::move(result.value());
}

} // namespace ll::mod_settings