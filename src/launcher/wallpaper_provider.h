#pragma once

#include "launcher/launcher_provider.h"

class ConfigService;
class WaylandConnection;

namespace hyprbar::theme {
  class ThemeService;
}

class WallpaperProvider : public LauncherProvider {
public:
  WallpaperProvider(
      ConfigService* config, WaylandConnection* wayland, hyprbar::theme::ThemeService* themeService = nullptr
  );

  std::string_view defaultPrefix() const override { return "wall"; }
  std::string_view id() const override { return "Wallpaper"; }
  std::string displayName() const override;
  std::string_view defaultGlyphName() const override { return "wallpaper-selector"; }
  bool supportsGrid() const override { return true; }
  bool trackUsage() const override { return true; }

  std::vector<LauncherResult> query(std::string_view text) const override;

  bool activate(const LauncherResult& result) override;

private:
  ConfigService* m_config = nullptr;
  WaylandConnection* m_wayland = nullptr;
  hyprbar::theme::ThemeService* m_themeService = nullptr;
};
