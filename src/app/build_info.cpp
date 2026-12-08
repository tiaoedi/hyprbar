#include "app/build_info.h"

#include "hyprbar_git_revision.h"

namespace noctalia::build_info {

  std::string_view version() noexcept { return HYPRBAR_VERSION; }

  std::string_view revision() noexcept { return HYPRBAR_GIT_REVISION; }

  std::string displayVersion() {
    std::string label = "v";
    label += version();

    constexpr std::string_view unknownRevision = "unknown";
    const std::string_view rev = revision();
    if (!rev.empty() && rev != unknownRevision) {
      label += " (";
      label += rev;
      label += ')';
    }
    return label;
  }

} // namespace noctalia::build_info
