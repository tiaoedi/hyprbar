#include "shell/bar/widgets/nightlight_widget_definition.h"

const hyprbar::bar::WidgetDefinition<std::monostate>& nightlightWidgetDefinition() {
  static const hyprbar::bar::WidgetDefinition<std::monostate> definition{
      .type = "nightlight",
  };
  return definition;
}
