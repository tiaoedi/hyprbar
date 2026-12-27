#include "shell/bar/widgets/screenshot_widget_definition.h"

#include "shell/bar/glyph_button_definition.h"

const hyprbar::bar::WidgetDefinition<ScreenshotWidget::Options>& screenshotWidgetDefinition() {
  using Options = ScreenshotWidget::Options;

  static const hyprbar::bar::WidgetDefinition<Options> definition{
      .type = "screenshot",
      .fields = hyprbar::bar::glyphButtonFields<Options>(),
  };
  return definition;
}
