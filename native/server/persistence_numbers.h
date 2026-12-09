#pragma once

#include <charconv>
#include <cmath>
#include <limits>
#include <locale>
#include <optional>
#include <ostream>
#include <string_view>

namespace helion::server {

// Decimal persistence is locale independent. Unlike stod, from_chars does not
// reject representable subnormals merely because conversion raised ERANGE.
// Unrepresentable underflow/overflow, partial parses and non-finite values fail.
inline std::optional<double> parsePersistenceDouble(std::string_view value) {
  if (!value.empty() && value.front() == '+') {
    value.remove_prefix(1);
    if (!value.empty() && (value.front() == '+' || value.front() == '-')) return std::nullopt;
  }
  if (value.empty()) return std::nullopt;
  double result = 0;
  const auto parsed = std::from_chars(value.data(), value.data() + value.size(),
                                      result, std::chars_format::general);
  if (parsed.ec != std::errc{} || parsed.ptr != value.data() + value.size() ||
      !std::isfinite(result)) return std::nullopt;
  return result;
}

inline void configurePersistenceNumbers(std::ostream& out) {
  out.imbue(std::locale::classic());
  out.precision(std::numeric_limits<double>::max_digits10);
}

} // namespace helion::server
