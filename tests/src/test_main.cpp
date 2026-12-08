#include <iostream>
#include <string_view>

#include "worm_tests/parse_tests/construct_tests/test_construct.h"
#include "worm_tests/parse_tests/test_parse.h"
#include "worm_tests/util_tests/string_tests/test_string.h"

int main() {
  std::pair<std::string_view, void (*)()> tests[] {
    {"`worm::parse`", worm_tests::parse_tests::test_parse},
    {"`worm::util::string`", worm_tests::util_tests::string_tests::test_string},
    {"`worm::parse::construct`",
      worm_tests::parse_tests::construct_tests::test_construct},
  };

  for (const auto& [name, test] : tests) {
    std::cout << "\nTesting " << name << "... ";
    std::cout.flush();
    test();
    std::cout << "\x1b[32mpass\x1b[0m";
  }

  std::cout << "\n\n\x1b[1;32mALL TESTS PASSED!\x1b[0m\n" << std::endl;
  return 0;
}
