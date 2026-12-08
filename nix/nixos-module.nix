{
  config,
  lib,
  ...
}:
let
  cfg = config.programs.hyprbar;
in
{
  # The module from this flake predates the module in nixpkgs.
  # To avoid conflicts, we disable the nixpkgs module.
  disabledModules = [ "programs/wayland/noctalia.nix" ];

  options.programs.hyprbar = {
    enable = lib.mkEnableOption "Whether to enable hyprbar, a lightweight Wayland shell and bar.";

    package = lib.mkOption {
      type = lib.types.nullOr lib.types.package;
      default = null;
      description = "The hyprbar package to install.";
    };

    systemd = {
      enable = lib.mkEnableOption "Enables a systemd user service for hyprbar.";

      target = lib.mkOption {
        type = lib.types.str;
        default = "graphical-session.target";
        example = "hyprland-session.target";
        description = "The systemd user target for the hyprbar service.";
      };
    };

    recommendedServices.enable = lib.mkEnableOption ''
      NixOS services used by Hyprbar v5 integrations, including NetworkManager,
      Bluetooth, UPower, and a power profile service.
    '';
  };

  config = lib.mkIf cfg.enable (
    lib.mkMerge [
      {
        hardware.graphics.enable = lib.mkDefault true;

        environment.systemPackages = lib.optional (cfg.package != null) cfg.package;

        systemd.user.services.hyprbar = lib.mkIf cfg.systemd.enable {
          description = "Hyprbar - A lightweight Wayland shell and bar";
          documentation = [ "https://docs.noctalia.dev/hyprbar/" ];
          partOf = [ cfg.systemd.target ];
          after = [ cfg.systemd.target ];
          before = lib.remove cfg.systemd.target [ "graphical-session.target" ];
          wantedBy = [ cfg.systemd.target ];
          restartTriggers = [ cfg.package ];

          environment.PATH = lib.mkForce null;

          serviceConfig = {
            Type = "notify";
            ExecStart = lib.getExe cfg.package;
            Restart = "on-failure";
          };
        };

        assertions = [
          {
            assertion = !cfg.systemd.enable || cfg.package != null;
            message = "programs.noctalia.package cannot be null when programs.noctalia.systemd.enable is true";
          }
        ];
      }

      (lib.mkIf cfg.recommendedServices.enable {
        networking.networkmanager.enable = lib.mkDefault true;
        hardware.bluetooth.enable = lib.mkDefault true;
        services.upower.enable = lib.mkDefault true;
        services.power-profiles-daemon.enable = lib.mkIf (!config.services.tuned.enable) (
          lib.mkDefault true
        );
      })
    ]
  );
}
