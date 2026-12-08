#ifndef WORM_PARSE_KEYWORDS_H
#define WORM_PARSE_KEYWORDS_H

#include <string_view>

namespace worm::parse::keywords {
inline constexpr std::string_view func_decl {"func"};
inline constexpr std::string_view condition {"if"};
/* It must hold that `is_identifier_char(vararg[0]) == true` */
inline constexpr std::string_view vararg {"vararg"};
inline constexpr std::string_view assignment {"="};
inline constexpr std::string_view comment {"#"};

/* 
 * Suffixes used in the configuration files to (dis)allow
 * either a script or a shell command pattern from being executed
 */
inline constexpr std::string_view cfg_script {"SCRIPT:"};
inline constexpr std::string_view cfg_pattern {"PATTERN:"};
} // namespace worm::parse::keywords

#endif // WORM_PARSE_KEYWORDS_H
