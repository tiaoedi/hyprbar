#include "shell/bar/widgets/power_profile_widget_definition.h"

const hyprbar::bar::WidgetDefinition<std::monostate>& powerProfileWidgetDefinition() {
  static const hyprbar::bar::WidgetDefinition<std::monostate> definition{
      .type = "power_profile",
  };
  return definition;
}
