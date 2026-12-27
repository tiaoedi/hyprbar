#pragma once

#include <algorithm>
#include <cstdlib>
#include <string>
#include <string_view>

namespace SysUtils {

  // Reads an HYPRBAR_* variable, falling back to the legacy NOCTALIA_* name
  // used before the rebrand so existing user scripts keep working.
  inline const char* getenvCompat(const char* name) {
    if (const char* value = std::getenv(name); value != nullptr) {
      return value;
    }
    constexpr std::string_view kModernPrefix = "HYPRBAR_";
    const std::string_view sv(name);
    if (sv.starts_with(kModernPrefix)) {
      const std::string legacyName = "NOCTALIA_" + std::string(sv.substr(kModernPrefix.size()));
      return std::getenv(legacyName.c_str());
    }
    return nullptr;
  }

  inline bool isEnvFlagOn(const char* name) {
    const char* s = getenvCompat(name);
    if (s == nullptr) {
      return false;
    }
    std::string_view sv(s);
    return !sv.empty() && sv != "0" && sv != "false" && sv != "no" && sv != "off";
  }

  // True for "cpuN" names (cpu0, cpu10, ...); rejects the aggregate "cpu" and anything else.
  inline bool isCpuN(std::string_view name) {
    return name.size() > 3
        && name.starts_with("cpu")
        && std::ranges::all_of(name.substr(3), [](char c) { return c >= '0' && c <= '9'; });
  }

} // namespace SysUtils
