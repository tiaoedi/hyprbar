#include "config/config_types.h"
#include "scripting/plugin_source_paths.h"
#include "tests/test_check.h"

#include <cstdlib>
#include <filesystem>
#include <string>

int main() {
  ::setenv("HYPRBAR_STATE_HOME", "/tmp/hyprbar-path-test-state", 1);
  ::setenv("HYPRBAR_DATA_HOME", "/tmp/hyprbar-path-test-data", 1);

  const PluginSourceConfig gitSource{
      .kind = PluginSourceKind::Git,
      .name = "official",
      .location = "https://example.invalid/plugins.git",
  };
  const PluginSourceConfig pathSource{
      .kind = PluginSourceKind::Path,
      .name = "dev",
      .location = "~/dev/hyprbar-plugins",
  };

  const std::filesystem::path stateRoot = "/tmp/hyprbar-path-test-state/hyprbar";
  TEST_CHECK(
      scripting::plugin_paths::localSourceRoot()
      == std::filesystem::path("/tmp/hyprbar-path-test-data/hyprbar/plugins")
  );
  TEST_CHECK(scripting::plugin_paths::sourceStorageRoot(gitSource) == stateRoot / "plugins/sources/official");
  TEST_CHECK(scripting::plugin_paths::gitRepoRoot(gitSource) == stateRoot / "plugins/sources/official/repo");
  TEST_CHECK(scripting::plugin_paths::gitMaterializedRoot(gitSource) == stateRoot / "plugins/materialized/official");
  TEST_CHECK(scripting::plugin_paths::registryRoot(gitSource) == stateRoot / "plugins/materialized/official");
  TEST_CHECK(isDefaultPluginSourceName("official"));
  TEST_CHECK(isDefaultPluginSourceName("community"));
  TEST_CHECK(!isDefaultPluginSourceName("dev"));
  // Path source registry root expands the user path
  TEST_CHECK(scripting::plugin_paths::registryRoot(pathSource).string().ends_with("/dev/hyprbar-plugins"));
  TEST_CHECK(scripting::plugin_paths::pathIsInside("/tmp/hyprbar/a/b", "/tmp/hyprbar"));
  // Parent path must not count as inside itself
  TEST_CHECK(!scripting::plugin_paths::pathIsInside("/tmp/hyprbar", "/tmp/hyprbar"));
  // Sibling prefix must not count as inside parent
  TEST_CHECK(!scripting::plugin_paths::pathIsInside("/tmp/hyprbar-other/a", "/tmp/hyprbar"));

  return 0;
}
