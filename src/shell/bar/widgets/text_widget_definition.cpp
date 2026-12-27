#include "shell/bar/widgets/text_widget_definition.h"

const hyprbar::bar::WidgetDefinition<TextWidget::Options>& textWidgetDefinition() {
  using hyprbar::bar::field;
  using Options = TextWidget::Options;

  static const hyprbar::bar::WidgetDefinition<Options> definition{
      .type = "text",
      .fields = {
          field<&Options::text>({
              .key = "text",
          }),
      },
  };
  return definition;
}
