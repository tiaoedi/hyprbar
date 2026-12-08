#pragma once

#include "core/application_identity.h"

// The shell's library identity: ~/.config/hyprbar, noctalia.log, HYPRBAR_* environment variables.
inline ApplicationIdentity shellApplicationIdentity() { return {.name = "hyprbar", .envPrefix = "HYPRBAR"}; }
