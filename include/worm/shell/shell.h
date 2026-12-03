#ifndef WORM_SHELL_H
#define WORM_SHELL_H

#include <sys/wait.h>
#include <unistd.h>

#include <set>
#include <string>
#include <vector>

namespace worm::shell {
inline std::set<std::string> malicious_cmds {
  "rm -rf",
  "shady_cmd",
};

void populate_blacklist(const std::string& config_path, bool allow_all = false);
/*
 * Assumes the input was safety-checked.
 *
 * @return: What was written in stdout.
 */
std::string execute(const std::vector<std::string>& params);
} // namespace worm::shell

#endif // WORM_SHELL_H
