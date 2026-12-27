#pragma once

#include "config/config_types.h"
#include "ui/controls/color_swatch_preview.h"

namespace hyprbar::theme {
  struct AvailablePalette;
  struct BuiltinPalette;
} // namespace hyprbar::theme

// Swatch strips shown next to palette names in pickers. Light mode previews the light variant; every other mode,
// including Auto, previews the dark one.
ColorSwatchPreview builtinPaletteSwatchPreview(const hyprbar::theme::BuiltinPalette& entry, ThemeMode mode);
// Community and custom palettes carry preview metadata; a palette without a light preview falls back to its dark one.
ColorSwatchPreview availablePaletteSwatchPreview(const hyprbar::theme::AvailablePalette& entry, ThemeMode mode);
