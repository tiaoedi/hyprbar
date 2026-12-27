#include "shell/bar/widgets/settings_widget_definition.h"

#include "shell/bar/glyph_button_definition.h"

const hyprbar::bar::WidgetDefinition<SettingsWidget::Options>& settingsWidgetDefinition() {
  using Options = SettingsWidget::Options;

  static const hyprbar::bar::WidgetDefinition<Options> definition{
      .type = "settings",
      .fields = hyprbar::bar::glyphButtonFields<Options>(),
      .glyph = [](const Options& options) { return options.glyph; },
  };
  return definition;
}
