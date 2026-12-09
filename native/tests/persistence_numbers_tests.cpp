#include "server/persistence_numbers.h"
#include "shared/flight.h"

#include <cstdint>
#include <clocale>
#include <cstring>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
void check(bool condition, const char* message) {
  if (!condition) throw std::runtime_error(message);
}
std::uint64_t bits(double value) {
  static_assert(sizeof(value) == sizeof(std::uint64_t));
  std::uint64_t result;
  std::memcpy(&result, &value, sizeof(value));
  return result;
}
double roundTrip(double value) {
  std::ostringstream out;
  helion::server::configurePersistenceNumbers(out);
  out << value;
  const auto parsed = helion::server::parsePersistenceDouble(out.str());
  check(parsed.has_value(), "writer output must load");
  check(bits(*parsed) == bits(value), "round trip changed a value or signed zero");
  return *parsed;
}
struct CommaNumbers : std::numpunct<char> {
  char do_decimal_point() const override { return ','; }
  char do_thousands_sep() const override { return '_'; }
  std::string do_grouping() const override { return "\3"; }
};
}

int main() {
  using helion::server::parsePersistenceDouble;
  const double minimum = std::numeric_limits<double>::denorm_min();
  for (const auto& sample : {
      std::pair{"2.9643938750474793e-323", minimum * 6},
      std::pair{"-2.9643938750474793e-323", -minimum * 6},
      std::pair{"4.9406564584124654e-324", minimum},
      std::pair{"-4.9406564584124654e-324", -minimum},
      std::pair{"0", 0.0}, std::pair{"+0", 0.0}, std::pair{"-0", -0.0},
      std::pair{"0.0", 0.0}, std::pair{"-0.0", -0.0},
      std::pair{"1.25", 1.25}, std::pair{"-123.5", -123.5},
      std::pair{"+1.5", 1.5}, std::pair{"1e-300", 1e-300}}) {
    const auto parsed = parsePersistenceDouble(sample.first);
    check(parsed && bits(*parsed) == bits(sample.second), "valid decimal rejected or changed");
    double value = *parsed;
    for (int cycle = 0; cycle < 20; ++cycle) value = roundTrip(value);
  }
  for (const char* invalid : {"", " ", " 1", "1 ", "1x", "1.0x", "1e", "+",
      "--1", "+-1", "++1", "0x1p-1074", "nan", "NaN", "nan(1)", "inf", "-inf",
      "infinity", "1e309", "-1e309", "1e-9999", "-1e-9999", "1e-324", "1,25"})
    check(!parsePersistenceDouble(invalid), "malformed or out-of-range decimal accepted");
  check(!parsePersistenceDouble(std::string_view("1\0x", 3)), "embedded NUL accepted");
  check(parsePersistenceDouble("0e-9999") == 0.0, "exact zero is not underflow");

  const auto previous = std::locale::global(std::locale(std::locale::classic(), new CommaNumbers));
  std::ostringstream output;
  helion::server::configurePersistenceNumbers(output);
  output << 1500 << ' ' << 1.5;
  check(output.str() == "1500 1.5", "persistence writer inherited locale punctuation");
  check(parsePersistenceDouble("1.5") == 1.5 && !parsePersistenceDouble("1,5"),
        "parser inherited locale punctuation");
  const std::string previousC = std::setlocale(LC_NUMERIC, nullptr);
  for (const char* candidate : {"en_DK.utf8", "de_DE.UTF-8", "fr_FR.UTF-8"}) {
    if (std::setlocale(LC_NUMERIC, candidate)) {
      check(parsePersistenceDouble("1.5") == 1.5 && !parsePersistenceDouble("1,5"),
            "parser inherited C numeric locale");
      roundTrip(minimum); roundTrip(-minimum);
    }
  }
  check(std::setlocale(LC_NUMERIC, previousC.c_str()) != nullptr, "cannot restore C locale");
  // Sample finite IEEE encodings independently of decimal conversion.
  std::uint64_t state = 0xa95b617a58c71e23ULL;
  for (int i = 0; i < 4096; ++i) {
    state ^= state << 13; state ^= state >> 7; state ^= state << 17;
    double value;
    std::memcpy(&value, &state, sizeof(value));
    if (std::isfinite(value)) roundTrip(value);
  }
  for (double value : {minimum, -minimum, std::numeric_limits<double>::min(),
       std::numeric_limits<double>::max(), std::numeric_limits<double>::lowest()}) roundTrip(value);
  std::locale::global(previous);

  // Real flight damping produces the same class of values; no physics change.
  helion::flight::State flight;
  flight.docked = false; flight.x = -500; flight.y = -400;
  flight.vx = 1; flight.vy = -0.5;
  for (int i = 0; i < 12000; ++i) {
    flight.input = {0, 0, 1}; flight.inputAge = 0;
    helion::flight::step(flight, 1.0 / 60);
  }
  check(std::fpclassify(flight.vx) == FP_SUBNORMAL && std::fpclassify(flight.vy) == FP_SUBNORMAL,
        "flight deceleration did not reach the failure boundary");
  roundTrip(flight.vx); roundTrip(flight.vy);
  std::cout << "Persistence finite-number, locale, bitwise round-trip and flight-damping checks passed\n";
}
