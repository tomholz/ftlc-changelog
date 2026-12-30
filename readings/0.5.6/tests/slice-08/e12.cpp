#include <unordered_set>
#include <unordered_map>
#include <string>
#include <vector>
#include <ranges>
#include <type_traits>
#include <cstdio>
int main() {
  std::printf("%d %d %d\n",
    (int)std::is_constructible_v<std::unordered_set<int>, std::from_range_t, std::vector<std::string>&>,
    (int)std::is_constructible_v<std::unordered_map<int, int>, std::from_range_t, std::vector<int>&>,
    (int)std::is_constructible_v<std::unordered_set<int>, std::from_range_t, std::vector<int>&>);
}
