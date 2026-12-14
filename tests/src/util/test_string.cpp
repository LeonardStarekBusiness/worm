#include <cassert>
#include <string>

#include "worm/util/string.h"
#include "worm_tests/util/util.h"

namespace worm::util::string {
namespace contains_keyword_tests {
void test_empty_haystack() {
  assert(!contains_keyword("func", ""));
}

void test_slightly_small_keyword() {
  assert(!contains_keyword("func", "fun"));
}

void test_should_contain_keyword() {
  assert(contains_keyword("func", "hello this is a cool func to test!"));
}

void test_keyword_at_start() {
  assert(contains_keyword("func", "func this is a cool hello to test!"));
}

void test_keyword_at_end() {
  assert(contains_keyword("func", "test! this is a cool hello to func"));
}

void test_keyword_has_adjacent_char_at_tail() {
  assert(!contains_keyword("func", "hello this is a cool funct to test!"));
}

void test_keyword_has_adjacent_char_at_head() {
  assert(!contains_keyword("func", "hello this is a cool ffunc to test!"));
}

void test_keyword_has_adjacent_char_surrounding() {
  assert(!contains_keyword("func", "hello this is a cool ffunction to test!"));
}

void test_keyword_is_in_string() {
  assert(!contains_keyword("func", "hello this is \"a cool func to test\"!"));
}

void test_haystack_has_many_strings() {
  assert(contains_keyword("func", "\"hello this\" is \"a cool func to test\" func!"));
}
} // namespace contains_keyword_tests

namespace unescape_str_delims_tests {
void test() {
  std::string expected {"Hello, \" World"};
  std::string actual {"Hello, \\\" World"};
  unescape_str_delims(actual);

  assert(actual == expected);
}
} // namespace unescape_str_delims_tests

namespace find_not_quoted_tests {
void test_with_quoted_needle() {
  auto actual {find_not_quoted("Lulu", "Hello, \"Lulu\" world!Lulu")};
  worm_tests::util::assert_eq(actual, static_cast<std::size_t>(20));
}

void test_without_quoted_needle() {
  auto actual {find_not_quoted("Lulu", "Hello, Luluworld!")};
  worm_tests::util::assert_eq(actual, static_cast<std::size_t>(7));
}

void test_normal_input() {
  auto actual(find_not_quoted("=", "x = \"tschinkifu\""));
  worm_tests::util::assert_eq(actual, static_cast<std::size_t>(2));
}

void test_mon_mon() {
  auto actual(find_not_quoted("==", "\"Mon\" == \"Mon\""));
  worm_tests::util::assert_eq(actual, static_cast<std::size_t>(6));
}
} // namespace find_not_quoted_tests
} // namespace worm::util::string

namespace worm_tests::util_tests::string_tests {
void test_string() {
  worm::util::string::contains_keyword_tests::test_empty_haystack();
  worm::util::string::contains_keyword_tests::test_slightly_small_keyword();
  worm::util::string::contains_keyword_tests::test_should_contain_keyword();
  worm::util::string::contains_keyword_tests::test_keyword_at_start();
  worm::util::string::contains_keyword_tests::test_keyword_at_end();
  worm::util::string::contains_keyword_tests::test_keyword_has_adjacent_char_at_tail();
  worm::util::string::contains_keyword_tests::test_keyword_has_adjacent_char_at_head();
  worm::util::string::contains_keyword_tests::
    test_keyword_has_adjacent_char_surrounding();
  worm::util::string::contains_keyword_tests::test_keyword_is_in_string();

  worm::util::string::unescape_str_delims_tests::test();

  worm::util::string::find_not_quoted_tests::test_with_quoted_needle();
}
} // namespace worm_tests::util_tests::string_tests
