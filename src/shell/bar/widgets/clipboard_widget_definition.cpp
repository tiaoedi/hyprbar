#include "shell/bar/widgets/clipboard_widget_definition.h"

#include "shell/bar/glyph_button_definition.h"

const hyprbar::bar::WidgetDefinition<ClipboardWidget::Options>& clipboardWidgetDefinition() {
  using Options = ClipboardWidget::Options;

  static const hyprbar::bar::WidgetDefinition<Options> definition{
      .type = "clipboard",
      .fields = hyprbar::bar::glyphButtonFields<Options>(),
      .glyph = [](const Options& options) { return options.glyph; },
  };
  return definition;
}
