#include "worm/parse/construct.h"

#include <cstddef>
#include <string>
#include <string_view>
#include <utility>

#include "worm/errors/err_info.h"
#include "worm/parse/keywords.h"
#include "worm/parse/parse.h"
#include "worm/parse/parse_error.h"
#include "worm/parse/types.h"
#include "worm/util/string.h"

namespace worm::parse::construct {
// NOTE: The logic in this will need to be updated once one line can contain more than
// one construct
Construct determine_construct(std::string_view line) {
  struct Triplet {
    const std::string_view keyword;
    const Construct construct;
    const bool wrapping_spaces;
  };

  if (line.empty()) {
    return Construct::Expression;
  }

  if (line[0] == types::shell_cmd_delim && line.ends_with(types::shell_cmd_delim)) {
    return Construct::ShellCmd;
  }

  static const Triplet map[] {
    {keywords::condition, Construct::Condition, true},
    {keywords::else_condition, Construct::Condition, true},
    {keywords::end_condition, Construct::Condition, true},
    {keywords::func_decl, Construct::FuncDecl, true},
  };

  for (const auto& [keyword, construct, wrapping_spaces] : map) {
    if (util::string::contains_keyword(keyword, line, wrapping_spaces)) {
      return construct;
    }
  }

  if (!parse::parse_assignment(line).first.empty()) {
    return Construct::Assignment;
  }

  if (!parse_statement(line).first.empty()) {
    return Construct::Statement;
  }

  return Construct::Expression;
}

std::pair<std::string_view, std::string_view> parse_statement(std::string_view line) {
  auto trimmed {util::string::trimmed_view(line)};
  if (trimmed.size() < 3 || !is_identifier_char(trimmed.front())) {
    return {"", ""};
  }

  std::string_view func_name;
  std::size_t param_start {};
  std::size_t level {0};
  bool in_params {false};
  bool escaped {false};
  bool in_str {false};

  for (std::size_t i {1}; i < trimmed.size(); ++i) {
    if (!in_params && trimmed[i] != '(' && !is_identifier_char(trimmed[i])) {
      return {"", ""};
    }

    if (!in_params) {
      if (trimmed[i] == '(') {
        in_params = true;
        param_start = i + 1;
        ++level;
        func_name = {trimmed.begin(), trimmed.begin() + i};
      }

      continue;
    }

    if (!escaped && trimmed[i] == types::str_delim) {
      in_str = !in_str;
      continue;
    } 

    if (!escaped && trimmed[i] == '\\') {
      escaped = true;
      continue;
    } else {
      escaped = false;
    }

    if (in_str) {
      continue;
    }

    if (trimmed[i] == '(') {
      ++level;
      continue;
    }

    if (trimmed[i] != ')') {
      continue;
    }

    if (level <= 1) {
      return {func_name, {trimmed.begin() + param_start, trimmed.begin() + i}};
    }

    --level;
  }

  return {"", ""};
}

std::string to_string(Construct construct) {
  switch (construct) {
    case Construct::Assignment: return "Assignment";
    case Construct::Condition: return "Condition";
    case Construct::Expression: return "Expression";
    case Construct::FuncDecl: return "FuncDecl";
    case Construct::Loop: return "Loop";
    case Construct::Statement: return "Statement";
    case Construct::ShellCmd: return "ShellCmd";
    default:
      throw ParseError {errors::ErrInfo {
        .msg {"Cannot convert construct to string: undefined construct!"}
      }};
  }
}
} // namespace worm::parse::construct
