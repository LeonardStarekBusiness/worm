#ifndef WORM_SHELL_H
#define WORM_SHELL_H

#include <sys/wait.h>
#include <unistd.h>

#include <set>
#include <string>
#include <vector>

namespace worm::shell {
inline std::set<std::string> blacklist {
  "rm -rf /",
  "--no-preserve-root",
  "/etc/shadow",
  "/etc/passwd",
  "/etc/gshadow",
  "~/.ssh",
  "~/.bash_history",
  "~/.zsh_history",
  "~/.aws",
  "~/.gnupg",
  "/proc/*/environ",
  "/var/log/auth.log",
  "/var/log/secure",
  "password",
};

/*
 * Reads the contents in @file `cfg_path` and adjusts blacklisted/whitelisted shell
 * commands accordingly
 * If any file cannot be opened, it is ignored (no error thrown)
 *
 * @param: `should_blacklist` is a boolean that decides whether 
 * read inputs are blacklisted or whitelisted
 *
 * @throw: Throws if @param `cur_file_name` is equal to one of the blacklisted scripts
 */
void populate_blacklist(
  const std::string& cfg_path,
  const std::string& cur_file_name,
  bool should_blacklist
);
/*
 * Assumes the input was safety-checked.
 *
 * @return: What was written in stdout.
 */
std::string execute(const std::vector<std::string>& params, bool xtrace = false);
} // namespace worm::shell

#endif // WORM_SHELL_H
