// Is a set or map constructible from a range whose elements do not convert?
#include <cstdio>
#include <map>
#include <memory_resource>
#include <ranges>
#include <set>
#include <string>
#include <type_traits>
#include <vector>
template <class C, class R> constexpr int can = std::is_constructible_v<C, std::from_range_t, R>;
int main() {
  std::printf("%d%d%d%d%d\n", can<std::set<int>, std::vector<std::string>>, can<std::map<int, int>, std::vector<int>>,
              can<std::set<int>, int>, can<std::pmr::set<int>, std::vector<std::string>>, can<std::set<int>, std::vector<short>>);
}
