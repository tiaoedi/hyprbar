# Packaging Hyprbar

Hyprbar is independently maintained. Source provenance and inherited attribution are documented in [`CREDITS.md`](CREDITS.md). Do not treat external package repositories as Hyprbar releases.

## Current package status

Prebuilt packages and checksums are published on the GitHub Releases page starting with v5.2.1: source tarballs, Fedora 44 and 45 x86_64 RPMs, their `.rpm.sha256` files, and a combined `SHA256SUMS`. The RPM spec targets Fedora 44/45 x86_64; package build/install verification is tracked separately from the successful source build and test run. Other distributions have not been validated. A NixOS derivation is maintained in the external `tiaoedi/Meu-Nix` repository and verified against v5.8.0.3; it is not a Hyprbar release artifact.

## Identity

| Field         | Hyprbar value                                                                                                                                                             |
| ------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Package       | `hyprbar`                                                                                                                                                                 |
| Version base  | `5.8.0.3` — upstream version `5.8.0` plus Hyprbar revision `3` (see [`UPSTREAM.md`](UPSTREAM.md))                                                                         |
| Executable    | `hyprbar`                                                                                                                                                                 |
| Desktop entry | `dev.hyprbar.Hyprbar.desktop`                                                                                                                                             |
| Icon          | `hyprbar` (original Hyprbar vector artwork)                                                                                                                               |
| Data          | `<prefix>/share/hyprbar/`                                                                                                                                                 |
| License       | MIT for the upstream source; bundled components retain their own licenses                                                                                                 |
| NixOS         | Maintained externally in [`tiaoedi/Meu-Nix`](https://github.com/tiaoedi/Meu-Nix) (`pkgs/hyprbar.nix`, pin `v5.8.0.3`); definitions are not published from this repository |
| Guix          | Package definitions are not included or verified in this fork                                                                                                             |

## Build and installed layout

Build with Meson and Ninja as described in [`BUILDING.md`](BUILDING.md). Distribution builds must not enable native CPU optimizations. The complete `assets/` directory is required at runtime; do not package only the executable.

```text
<prefix>/bin/hyprbar
<prefix>/share/hyprbar/assets/...
<prefix>/share/applications/dev.hyprbar.Hyprbar.desktop
<prefix>/share/icons/hicolor/scalable/apps/hyprbar.svg
```

The runtime also supports a portable bundle containing `hyprbar` and `assets/`. Asset lookup is implemented in `lib/core/files/resource_paths.cpp`; `HYPRBAR_APP_ASSETS_DIR` and `HYPRBAR_LIBRARY_ASSETS_DIR` are the explicit asset-root overrides. Confirm this lookup and the staged install tree whenever asset names or Meson install rules change.

The RPM spec generates Bash, Zsh, and Fish completions from the freshly built executable. Its `%check` uses isolated HOME/XDG directories. See [`packaging/rpm/README.md`](packaging/rpm/README.md) for source archive and build commands.

## Runtime integrations and compatibility boundary

Hyprbar is a Wayland shell, not a compositor, login manager, or greeter. It may claim freedesktop notification and StatusNotifier services; avoid running competing hosts for those services in the same session.

Some identifiers intentionally retain historical spelling because they are public integration contracts or persistent formats: plugin API namespace `hyprbar.*`, glyph prefix `hyprbar-glyph:`, encrypted-store format `HYPRBARENC1`, and the optional greeter helper interface (`hyprbar-greeter`). Preserve these until a versioned migration is designed. Other internal implementation names are not product branding; review behavior, persistence, external consumers, and migration safety before changing them.

Hyprbar configuration, state, data, cache, runtime socket, and desktop identity use Hyprbar-specific names. The legacy configuration importer is an explicit migration path: preview is the default, `--apply` is required to copy, private state is excluded by default, and destination files are not overwritten.
