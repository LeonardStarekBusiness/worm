#include "worm/util/filesystem.h"

#include <cstdlib>
#include <string>

namespace worm::util::filesystem {
std::string head(const std::string& path) {
  auto pos {path.rfind('/')};
  if (pos == std::string::npos) {
    return path;
  }

  return {
    path.begin() + static_cast<std::string::difference_type>(pos) + 1,
    path.end()
  };
}

std::string resolve_home(const std::string& path) {
  if (path.empty() || path[0] != '~' || (path.size() > 1 && path[1] != '/')) {
    return path;
  }

  const char* home {std::getenv("HOME")};
  if (!home) {
    return path;
  }

  std::string extended {home};
  extended.append(path.begin() + 1, path.end());

  return extended;
}
} // namespace worm::util::filesystem
