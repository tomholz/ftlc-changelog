#include <cstdio>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
using P = std::pair<int, int>;
int main() {
  std::printf("%d %d\n", std::is_assignable_v<P&, std::tuple<int, long>>, std::is_assignable_v<P&, std::tuple<std::string, int>>);
}
