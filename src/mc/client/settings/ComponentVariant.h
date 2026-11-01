#pragma once

#include "mc/_HeaderOutputPredefine.h"

#ifdef LL_PLAT_C
#include "mc/client/settings/ActionComponent.h"
#include "mc/client/settings/BannerComponent.h"
#include "mc/client/settings/BooleanComponent.h"
#include "mc/client/settings/GroupInfoComponent.h"
#include "mc/client/settings/NumberComponent.h"
#include "mc/client/settings/OptionComponent.h"
#include "mc/client/settings/StringComponent.h"
#include "mc/client/settings/TextComponent.h"
#endif

namespace Settings {

#ifdef LL_PLAT_C
using ComponentVariant = ::std::variant<
    ::Settings::BooleanComponent,
    ::Settings::NumberComponent<int>,
    ::Settings::NumberComponent<float>,
    ::Settings::OptionComponent,
    ::Settings::StringComponent,
    ::Settings::ActionComponent,
    ::Settings::TextComponent,
    ::Settings::GroupInfoComponent,
    ::Settings::BannerComponent>;

using ComponentList = ::std::vector<::std::unique_ptr<ComponentVariant>>;

template <typename T, typename... Args>
::std::unique_ptr<ComponentVariant> makeComponent(Args&&... args) {
    return ::std::make_unique<ComponentVariant>(::std::in_place_type<T>, ::std::forward<Args>(args)...);
}
#endif

} // namespace Settings
