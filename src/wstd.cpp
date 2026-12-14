#include "worm/wstd.h"

#include <sys/wait.h>
#include <unistd.h>

#include <chrono>
#include <cstddef>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "worm/errors/err_info.h"
#include "worm/functions/function_error.h"
#include "worm/parse/types.h"
#include "worm/util/string.h"

namespace {
std::string read_pipe_to_string(int fd) {
  std::string result;
  char buf[4'096];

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

namespace worm::wstd {
void print_n(const std::vector<std::string>& params) {
  for (const auto& str : params) {
    std::cout << util::string::strip_circumfix(str, parse::types::str_delim);
  }
}

void println_n(const std::vector<std::string>& params) {
  if (params.empty()) {
    std::cout << '\n';
  }

  for (const auto& str : params) {
    std::cout << util::string::strip_circumfix(str, parse::types::str_delim) << '\n';
  }
}

void printkvln_n(const std::vector<std::string>& params) {
  if (params.size() % 2) {
    throw functions::FunctionError {
      errors::ErrInfo {.msg {"Error executing `worm::wstd::printkvln_n()`: an even "
                             "number of arguments must be provided!"}}
    };
  }

  for (std::size_t i {0}; i + 1 < params.size(); i += 2) {
    std::cout << util::string::strip_circumfix(params[i], parse::types::str_delim)
              << ": "
              << util::string::strip_circumfix(params[i + 1], parse::types::str_delim)
              << '\n';
  }
}

/* Assumes the input was safety checked.
 * Calls bash.
 * Lol.
 * @return: What was written in stdout.
 */
std::string bash_expr(const std::vector<std::string>& params) {
  int pipefd[2];
  pid_t pid;

  if (pipe(pipefd) < 0) {
    throw worm::functions::FunctionError {worm::errors::ErrInfo {
      .msg {"Pipe syscall failure! Try not running this on a microwave."},
    }};
  }
  if ((pid = fork()) < 0) {
    close(pipefd[0]);
    close(pipefd[1]);
    throw worm::functions::FunctionError {worm::errors::ErrInfo {
      .msg {"Fork syscall failure! Try not running this on a microwave."},
    }};
  }
  if (pid == 0) // in the child
  {
    dup2(pipefd[1], 1);
    close(pipefd[0]);
    close(pipefd[1]);
    std::vector<const char*> argv;
    argv.reserve(params.size() + 1);
    for (const auto& s : params) {
      argv.push_back(s.c_str());
    }
    argv.push_back(nullptr);
    execvp("/bin/bash", const_cast<char* const*>(argv.data()));
    throw worm::functions::FunctionError {worm::errors::ErrInfo {
      .msg {"Bash executable not found. Why can't you leave your computer as it is???"},
    }};
  }
  std::string output = read_pipe_to_string(pipefd[0]);
  close(pipefd[0]);
  close(pipefd[1]);
  return (output);
}

void sleep_ms_1(const std::vector<std::string>& params) {
  if (params.empty()) {
    std::this_thread::sleep_for(std::chrono::milliseconds(0));
  }

  if (!parse::types::is_int(params[0])) {
    throw functions::FunctionError {errors::ErrInfo {
      .msg {"Error executing `worm::wstd::sleep_1()`: expects an integer parameter!"}
    }};
  }

  std::this_thread::sleep_for(std::chrono::milliseconds(std::stoi(params[0])));
}
} // namespace worm::wstd
