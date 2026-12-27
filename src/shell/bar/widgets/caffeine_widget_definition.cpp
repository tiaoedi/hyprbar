#include "shell/bar/widgets/caffeine_widget_definition.h"

const hyprbar::bar::WidgetDefinition<std::monostate>& caffeineWidgetDefinition() {
  static const hyprbar::bar::WidgetDefinition<std::monostate> definition{
      .type = "caffeine",
  };
  return definition;
}
