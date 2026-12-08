<p align="center">
  <img src="assets/freedo.svg" alt="Freedo, the GNU Linux-libre mascot" width="180" />
</p>

The Freedo artwork is separately licensed under GFDL 1.3-or-later and is a trademark of GNU Linux-libre. See
[`assets/licenses/FREEDO-NOTICE.md`](assets/licenses/FREEDO-NOTICE.md). The notice must be clarified with FSFLA before
public redistribution of builds carrying the mark.

## Features

- Multi-monitor bars, taskbar, workspaces, tray, media, network, battery, brightness, weather, clipboard, and custom widgets.
- Dock, launcher, control center, notifications, wallpaper picker, OSDs, lock screen, session panel, and desktop widgets.
- TOML configuration with hot reload, GUI-managed overrides, themes, templates, and runtime IPC.
- Wayland integration for layer-shell, session lock, idle behavior, clipboard, foreign toplevels, workspaces, and fractional scaling.
- Compositor integrations including Niri, Hyprland, Sway, Scroll, Mango, Labwc, and dwl, with capabilities depending on compositor protocols and IPC.

# Hyprbar

Hyprbar is a native Wayland desktop shell for people who want a polished, configurable Linux desktop without stitching together a separate bar, launcher, notification daemon, lock screen, wallpaper tool, and settings UI.

It provides the shell layer around your compositor: bars, widgets, dock, launcher, control center, notifications, wallpaper, lock screen, session actions, clipboard history, OSDs, tray integration, and desktop widgets. The project is built directly on Wayland and OpenGL ES with no Qt or GTK dependency, so the UI, rendering, configuration, and IPC model are designed as one cohesive shell instead of a collection of unrelated panels and scripts.

## Why Hyprbar?

Most Wayland setups leave the desktop shell to a stack of small tools: one bar, another launcher, another notification daemon, a lock screen, a wallpaper daemon, scripts for session actions, and separate config formats for each piece. That can be flexible, but it also makes a complete desktop feel fragile and hard to keep visually consistent.

Hyprbar solves that by providing one configurable shell layer that owns the common desktop surfaces and services while still fitting into compositor-driven Wayland workflows. It is meant for users who want the control of a custom desktop environment with fewer moving parts and a consistent UI.

Configuration and feature references are in [`docs/user/`](docs/user/). Plugin scripts retain the upstream `hyprbar.*`
runtime API namespace for compatibility; see the plugin documentation before reusing upstream plugins.

## License and attribution

- Multi-monitor bars with configurable widgets, taskbar, workspaces, system tray, media, network, battery, brightness, weather, clipboard, and custom script-backed widgets.
- Dock, launcher, control center, notification toasts/history, wallpaper picker, OSD overlays, lock screen, session panel, and desktop widgets.
- TOML configuration with hot reload, GUI-managed overrides, theme/palette support, template application, and IPC for runtime control.
- Direct Wayland integration for layer-shell, session lock, idle behavior, clipboard, foreign toplevels, workspaces, fractional scaling, and compositor-specific workspace backends where needed.

## Wayland Compositor Support

Hyprbar supports Wayland compositors that provide the layer-shell protocols it needs for shell surfaces. Workspace integration works through compositor-native backends where needed, or through `ext-workspace-v1` on compositors that implement it.

Current compositor integrations include Niri, Hyprland, Sway, Scroll, Mango, Labwc, dwl, and other compatible Wayland compositors. Other compositors may run Hyprbar but can have reduced workspace, window, output, or session-action integration depending on the protocols and IPC they expose.

## Scope

Hyprbar is a desktop shell, not a full desktop environment. It provides the visual and service layer around your Wayland compositor; window management, compositor configuration, and standalone desktop applications belong elsewhere, and non-essential features live in plugins. See [SCOPE.md](SCOPE.md) for what the project takes on and declines.

## Build from source

Source dependencies, distro-specific package commands, build modes, and install layouts live in [BUILDING.md](BUILDING.md).

## Configuration

A ready-to-use starting config with all defaults is at [example.toml](example.toml). The full configuration reference lives in the [documentation site](https://docs.noctalia.dev/hyprbar/). The source MDX files are in [`docs/user/`](docs/user/); sync them to a local docs checkout with `tools/sync-docs.sh`.

## Contributing

Developer notes, code style, contribution rules, testing, project layout, and debugging commands live in [CONTRIBUTING.md](CONTRIBUTING.md). The architecture and its invariants are described in [ARCHITECTURE.md](ARCHITECTURE.md).

See [MAINTAINERS.md](MAINTAINERS.md) for trusted release signers and the signature policy.

Bug reports, fixes, documentation updates, themes, and configuration examples are welcome. For general help and design discussion, join the community on [Discord](https://discord.noctalia.dev).

## Credits

Thank you to the [contributors](https://github.com/hyprbar-dev/hyprbar/graphs/contributors) and community members who test Hyprbar, report issues, share configurations, and help shape the project.

## Donations

Donations are appreciated but completely optional.

<p>
  <a href="https://www.buymeacoffee.com/hyprbar">
    <img src="https://img.shields.io/badge/Buy_Me_a_Coffee-FFF59B?style=for-the-badge&logo=buymeacoffee&logoColor=070722&labelColor=FFF59B" alt="Buy Me a Coffee">
  </a>
  <a href="https://ko-fi.com/hyprbardev">
    <img src="https://img.shields.io/badge/Ko--fi-FFF59B?style=for-the-badge&logo=kofi&logoColor=070722&labelColor=FFF59B" alt="Ko-fi">
  </a>
</p>

## License

MIT License. See [LICENSE](LICENSE) for details.

## Packaging

Distro packaging notes (description, deps, install layout, Meson options) live in [PACKAGING.md](PACKAGING.md).

## Star History

<p align="center">
  <a href="https://noctalia.dev/shell">
    <img src="https://api.noctalia.dev/stars-animated/hyprbar" alt="Star History" />
  </a>
</p>
