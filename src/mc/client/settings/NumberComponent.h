#pragma once

#include "mc/_HeaderOutputPredefine.h"

#ifdef LL_PLAT_C
#include "mc/client/settings/Component.h"
#include "mc/client/settings/INumberDataProvider.h"
#endif

namespace Settings {

#ifdef LL_PLAT_C
template <typename T0>
class NumberComponent : public ::Settings::Component<NumberComponent<T0>> {
public:
    ::ll::TypedStorage<8, 8, ::std::unique_ptr<::Settings::INumberDataProvider<T0>>>       mDataProvider;
    ::ll::TypedStorage<4, 4, T0>                                                           mScaleFactor;
    ::ll::TypedStorage<4, 8, ::std::optional<T0>>                                          mStep;
    ::ll::TypedStorage<8, 64, ::std::function<::std::optional<::std::string>(T0, T0, T0)>> mValueTextOverrideProvider;
};

#else
template <typename T0>
class NumberComponent {};
#endif

} // namespace Settings
