#pragma once

#include <string>
#include <string_view>

namespace hyprbar::build_info {

  std::string_view version() noexcept;

  std::string_view revision() noexcept;

  std::string displayVersion();

} // namespace hyprbar::build_info
