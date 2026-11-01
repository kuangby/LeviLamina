#pragma once

#include "mc/_HeaderOutputPredefine.h"

#ifdef LL_PLAT_C
#include "mc/client/settings/ComponentState.h"
#include "mc/client/settings/ComponentVariant.h"
#include "mc/options/option_types/OptionID.h"
#endif

class IOptionRegistry;

namespace Settings {

template <typename T0, typename T1>
class BaseBuilder {
#ifdef LL_PLAT_C
public:
    // member variables
    ::ll::TypedStorage<8, 32, ::std::string>                  mId;
    ::ll::TypedStorage<8, 32, ::std::string>                  mName;
    ::ll::TypedStorage<8, 40, ::std::optional<::std::string>> mDescription;
    ::ll::TypedStorage<8, 72, ::std::optional<::std::function<::std::optional<::std::string>(T1 const&)>>>
        mOptNameProvider;
    ::ll::TypedStorage<8, 72, ::std::optional<::std::function<::std::optional<::std::string>(T1 const&)>>>
        mOptDescriptionProvider;
    ::ll::TypedStorage<
        8,
        72,
        ::std::optional<::std::function<::Settings::ComponentState(T1 const&, ::Settings::ComponentState)>>>
                                                                                         mOptStateOverrideProvider;
    ::ll::TypedStorage<8, 16, ::std::set<::OptionID>>                                    mOptionDependencies;
    ::ll::TypedStorage<8, 8, ::IOptionRegistry*>                                         mOptions;
    ::ll::TypedStorage<8, 24, ::std::vector<::std::reference_wrapper<ComponentVariant>>> mSettingsDependencies;
    ::ll::TypedStorage<1, 1, bool>                                                       mIsPIIData;
    ::ll::TypedStorage<1, 1, bool>                                                       mCheckForNameOverrides;

    BaseBuilder(::std::string_view id, ::std::string_view name)
    : mId(id),
      mName(name),
      mOptions(nullptr),
      mIsPIIData(false),
      mCheckForNameOverrides(false) {}
#endif
};

} // namespace Settings
