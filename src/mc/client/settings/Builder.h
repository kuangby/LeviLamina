#pragma once

#include "mc/_HeaderOutputPredefine.h"
#include "mc/client/settings/BaseBuilder.h"
#include "mc/client/settings/ComponentVariant.h"

#ifdef LL_PLAT_C
#include "mc/client/settings/BooleanConfirmationRequest.h"
#include "mc/client/settings/IBooleanDataProvider.h"
#endif

namespace Settings {

template <typename T0>
class Builder : public BaseBuilder<Builder<T0>, T0> {
public:
#ifdef LL_PLAT_C
    ::std::optional<::std::unique_ptr<ComponentVariant>> build();

    ~Builder();
#endif
};

#ifdef LL_PLAT_C

template <>
class Builder<::Settings::BooleanComponent>
: public BaseBuilder<Builder<::Settings::BooleanComponent>, ::Settings::BooleanComponent> {
public:
    ::ll::TypedStorage<8, 8, ::std::unique_ptr<::Settings::IBooleanDataProvider>> mDataProvider;
    ::ll::TypedStorage<8, 72, ::std::optional<::std::function<::std::vector<::Settings::BooleanConfirmationRequest>()>>>
        mOptConfirmationRequestsProvider;

    LLAPI Builder(::std::string_view id, ::std::string_view name) : BaseBuilder(id, name) {}
    MCAPI ::std::optional<::std::unique_ptr<ComponentVariant>> build();
    MCAPI ~Builder();
};

#endif

} // namespace Settings
