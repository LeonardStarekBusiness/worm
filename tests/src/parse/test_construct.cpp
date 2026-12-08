#include "worm_tests/parse_tests/construct_tests/test_construct.h"

#include <string_view>
#include <utility>

#include "worm/parse/construct.h"
#include "worm_tests/util/util.h"

namespace worm::parse::construct {
namespace parse_statement_tests {
void test_normal_input() {
  std::pair<std::string_view, std::string_view> exp {"println", "\"Hello \\\" World\""};
  std::pair act {parse_statement("println(\"Hello \\\" World\")")};
  worm_tests::util::assert_eq(act, exp);

  std::pair<std::string_view, std::string_view> ex {"function", "\"str\""};
  std::pair ac {parse_statement(" function(\"str\")  ")};
  worm_tests::util::assert_eq(ac, ex);

  std::pair<std::string_view, std::string_view> e {"function", "another_function(lel)"};
  std::pair a {parse_statement(" function(another_function(lel))  ")};
  worm_tests::util::assert_eq(a, e);

  std::pair<std::string_view, std::string_view> expected {
    "function",
    "another_function(lel), \"string\", tester()"
  };

  std::pair actual {
    parse_statement(" function(another_function(lel), \"string\", tester())  ")
  };

  worm_tests::util::assert_eq(actual, expected);
}

void test_unmatched_outer_paren() {
  std::pair<std::string_view, std::string_view> expected {"", ""};
  std::pair actual {
    parse_statement(" function((another_function(lel), \"string\", tester())  ")
  };

  worm_tests::util::assert_eq(actual, expected);
}

void test_unmatched_inner_paren() {
  std::pair<std::string_view, std::string_view> expected {"", ""};
  std::pair actual {
    parse_statement(" function(another_function((lel), \"string\", tester())  ")
  };

  worm_tests::util::assert_eq(actual, expected);
}
} // namespace parse_statement_tests
} // namespace worm::parse::construct

namespace worm_tests::parse_tests::construct_tests {
void test_construct() {
  worm::parse::construct::parse_statement_tests::test_normal_input();
  worm::parse::construct::parse_statement_tests::test_unmatched_outer_paren();
  worm::parse::construct::parse_statement_tests::test_unmatched_inner_paren();
}
} // namespace worm_tests::parse_tests::construct_tests
