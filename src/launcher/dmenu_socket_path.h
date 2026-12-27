#pragma once

#include <string>

namespace hyprbar::launcher {

  struct DmenuSocketPathResult {
    std::string path;
    std::string error;
  };

  DmenuSocketPathResult resolveDmenuSocketPath();

} // namespace hyprbar::launcher
