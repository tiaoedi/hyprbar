#pragma once

namespace hyprbar::theme {

  // Entry point for `hyprbar theme <image> [options]`. Returns a process exit
  // code. Does not touch Application / event loop / config — pure function of
  // (argv, stdout, stderr).
  int runCli(int argc, char* argv[]);

} // namespace hyprbar::theme
