#ifndef WORM_UTIL_FILESYSTEM_H
#define WORM_UTIL_FILESYSTEM_H

#include <string>

namespace worm::util::filesystem {
/*
 * @return: Returns the head of the path
 *
 * Example:
 * `head("/home/alice/file.txt")` -> "file.txt"
 */
[[nodiscard]] std::string head(const std::string& path);
/*
 * Resolves `~` to the home directory and returns the resolved path
 */
[[nodiscard]] std::string resolve_home(const std::string& path);
} // namespace worm::util::filesystem

#endif // WORM_UTIL_FILESYSTEM_H
