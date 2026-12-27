#include "shell/bar/widgets/notification_widget_definition.h"

const hyprbar::bar::WidgetDefinition<NotificationWidget::Options>& notificationWidgetDefinition() {
  using hyprbar::bar::field;
  using Options = NotificationWidget::Options;

  static const hyprbar::bar::WidgetDefinition<Options> definition{
      .type = "notifications",
      .fields = {
          field<&Options::hideWhenNoUnread>({
              .key = "hide_when_no_unread",
          }),
      },
  };
  return definition;
}
