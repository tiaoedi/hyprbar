#include "shell/bar/widgets/color_picker_widget_definition.h"

#include "shell/bar/glyph_button_definition.h"

const hyprbar::bar::WidgetDefinition<ColorPickerWidget::Options>& colorPickerWidgetDefinition() {
  using Options = ColorPickerWidget::Options;

  static const hyprbar::bar::WidgetDefinition<Options> definition{
      .type = "color_picker",
      .fields = hyprbar::bar::glyphButtonFields<Options>(),
      .glyph = [](const Options& options) { return options.glyph; },
  };
  return definition;
}
