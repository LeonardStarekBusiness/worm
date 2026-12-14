#include "worm/shell/shell.h"

#include <format>
#include <fstream>
#include <iostream>
#include <string>

#include "worm/errors/err_info.h"
#include "worm/errors/interpreter_error.h"
#include "worm/functions/function_error.h"
#include "worm/parse/keywords.h"
#include "worm/util/string.h"

namespace worm::shell {
namespace {
std::string read_pipe_to_string(int fd) {
  std::string result;
  char buf[4096];

  for (;;) {
    ssize_t n = read(fd, buf, sizeof(buf));
    if (n > 0) {
      result.append(buf, static_cast<size_t>(n));
    } else if (n == 0) {
      break; // EOF
    } else if (errno != EINTR) {
      throw worm::functions::FunctionError {worm::errors::ErrInfo {
        .msg {"Read syscall failure! Throw away your garbage PC!"},
      }};
    }
  }

  return result;
}
} // namespace

void populate_blacklist(
  const std::string& cfg_path,
  const std::string& cur_file_name,
  bool should_blacklist
) {
  std::string line;
  if (cfg_path.empty()) {
    return;
  }

  std::ifstream file {cfg_path};
  if (!file.is_open()) {
    return;
  }

  while (std::getline(file, line)) {
    util::string::trim(line);
    if (line.starts_with(parse::keywords::cfg_pattern)) {
      std::string s {line.begin() + parse::keywords::cfg_pattern.size(), line.end()};
      if (should_blacklist) {
        blacklist.insert(s);
      } else {
        std::erase_if(blacklist, [&s](const auto& pattern) {
          return pattern.find(s) != std::string::npos;
        });
      }
    } else if (
      line.starts_with(parse::keywords::cfg_script)
      && std::string {line.begin() + parse::keywords::cfg_script.size(), line.end()}
        == cur_file_name
    ) {
      if (should_blacklist) {
        throw errors::InterpreterError {errors::ErrInfo {
          .msg {std::format("Error executing {}: file is blacklisted!", cur_file_name)}
        }};
      } else {
        blacklist.clear();
        return;
      }
    }
  }

  should_blacklist = false;
}

std::string execute(const std::vector<std::string>& params, bool xtrace) {
  if (params.empty()) {
    return {};
  }

  for (const auto& param : params) {
    // NOTE: If the logic of parameter passing is changed,
    // this part might need to be relocated/adjusted
    if (xtrace) {
      std::cout << "\x1b[2mxtrace: " << param << "\n\x1b[m";
    }

    for (const auto& cmd : blacklist) {
      if (param.contains(cmd)) {
        throw errors::InterpreterError {errors::ErrInfo {
          .msg {std::format("Possibly malicious command rejected: {}", param)}
        }};
      }
    }
  }

  int pipefd[2];
  if (pipe(pipefd) < 0) {
    throw worm::functions::FunctionError {worm::errors::ErrInfo {
      .msg {"Pipe syscall failure! Try not running this on a microwave."},
    }};
  }

  pid_t pid {fork()};
  if (pid < 0) {
    close(pipefd[0]);
    close(pipefd[1]);
    throw worm::functions::FunctionError {worm::errors::ErrInfo {
      .msg {"Fork syscall failure! Try not running this on a microwave."},
    }};
  }

  if (pid == 0) { // in the child
    close(pipefd[0]);
    if (dup2(pipefd[1], STDOUT_FILENO) < 0 || dup2(pipefd[1], STDERR_FILENO) < 0) {
      _exit(127);
    }

    close(pipefd[1]);
    std::vector<const char*> argv;
    argv.reserve(params.size() + 3);

    argv.push_back("bash");
    argv.push_back("-c");

    for (const auto& param : params) {
      argv.emplace_back(param.c_str());
    }

    argv.push_back(nullptr);
    execvp("/bin/bash", const_cast<char* const*>(argv.data()));
    _exit(127);
  }

  close(pipefd[1]);
  std::string output;

  try {
    output = read_pipe_to_string(pipefd[0]);
  } catch (...) {
    close(pipefd[0]);
    int status;

    while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {}
    throw;
  }

  close(pipefd[0]);
  int status;

  while (waitpid(pid, &status, 0) < 0) {
    if (errno != EINTR) {
      throw errors::InterpreterError {
        errors::ErrInfo {.msg {"Error executing shell command: waitpid() failed!"}}
      };
    }
  }

  if (output.ends_with('\n')) {
    output.pop_back();
  }

  return output;
}
} // namespace worm::shell
