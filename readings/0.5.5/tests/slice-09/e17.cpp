#include <format>
#include <iostream>
#include <vector>
struct Row { std::vector<int> v; };
template <> struct std::formatter<Row> {
  std::range_formatter<int> f;
  constexpr auto parse(std::format_parse_context& pc) {
    auto it = f.parse(pc);
    f.set_brackets("<", ">");
    return it;
  }
  auto format(const Row& r, std::format_context& fc) const { return f.format(r.v, fc); }
};
int main() { std::cout << std::format("{:n} {}\n", Row{{1, 2}}, Row{{3, 4}}); }
