#pragma once

namespace hyprbar::config {

  // Entry point for `hyprbar config <command> [options]`. Returns a process
  // exit code. Pure CLI helper; does not start Application or mutate live config.
  int runCli(int argc, char* argv[]);

} // namespace hyprbar::config
