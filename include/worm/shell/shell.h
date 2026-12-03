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

/*
 * Reads the contents in @file `cfg_path` and adjusts blacklisted/whitelisted shell
 * commands accordingly
 * If any file cannot be opened, it is ignored (no error thrown)
 *
 * @param: `blacklist` is a boolean that decides whether read inputs are blacklisted 
 * or whitelisted
 *
 * @throw: Throws if @param `cur_file_name` is equal to one of the blacklisted scripts
 */
void populate_blacklist(
  const std::string& cfg_path,
  const std::string& cur_file_name,
  bool blacklist
);
/*
 * Assumes the input was safety-checked.
 *
 * @return: What was written in stdout.
 */
std::string execute(const std::vector<std::string>& params);
} // namespace worm::shell

#endif // WORM_SHELL_H
