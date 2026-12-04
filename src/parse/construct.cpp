#include "worm/parse/construct.h"

#include <algorithm>
#include <string>
#include <string_view>
#include <utility>

#include "worm/parse/keywords.h"
#include "worm/parse/parse.h"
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
    {keywords::func_decl, Construct::FuncDecl, true},
    {keywords::assignment, Construct::Assignment, false},
  };

  for (const auto& [keyword, construct, wrapping_spaces] : map) {
    if (util::string::contains_keyword(keyword, line, wrapping_spaces)) {
      return construct;
    }
  }

  if (!parse_statement(line).first.empty()) {
    return Construct::Statement;
  }

  return Construct::Expression;
}

std::pair<std::string_view, std::string_view> parse_statement(std::string_view line) {
  auto trimmed {util::string::trimmed_view(line)};
  if (trimmed.size() < 3 || trimmed[0] == '(') {
    return {"", ""};
  }

  auto open_pos {trimmed.find('(')};
  if (
    open_pos == std::string::npos || trimmed[trimmed.size() - 1] != ')'
    || !std::all_of(trimmed.begin(), trimmed.begin() + open_pos, is_identifier_char)
  ) {
    return {"", ""};
  }

  return {
    {trimmed.begin(), trimmed.begin() + open_pos},
    {trimmed.begin() + open_pos + 1, trimmed.end() - 1}
  };
}
} // namespace worm::parse::construct
