#ifndef WORM_EXPRESSION_OPERATOR_H
#define WORM_EXPRESSION_OPERATOR_H

#include <string>
#include <string_view>

#include "worm/parse/keywords.h"

namespace worm::expression {
enum class Operator {
  Addition,
  Subtraction,
  Multiplication,
  Equality,
  Inequality,
  LogicalAnd,
  LogicalOr,
  LogicalXOR,
  Less,
  LessEqual,
  Greater,
  GreaterEqual
};

inline constexpr std::pair<std::string_view, Operator> operators[] {
  {parse::keywords::addition, Operator::Addition},
  {parse::keywords::subtraction, Operator::Subtraction},
  {parse::keywords::multiplication, Operator::Multiplication},
  {parse::keywords::equality, Operator::Equality},
  {parse::keywords::inequality, Operator::Inequality},
  {parse::keywords::logical_and, Operator::LogicalAnd},
  {parse::keywords::logical_or, Operator::LogicalOr},
  {parse::keywords::logical_xor, Operator::LogicalXOR},
  {parse::keywords::less, Operator::Less},
  {parse::keywords::less_equal, Operator::LessEqual},
  {parse::keywords::greater, Operator::Greater},
  {parse::keywords::greater_equal, Operator::GreaterEqual},
};

std::string evaluate(std::string_view lop, Operator op, std::string_view rop);
std::string to_string(Operator op);
std::string to_string(bool boolean);
} // namespace worm::expression

#endif // WORM_EXPRESSION_OPERATOR_H
