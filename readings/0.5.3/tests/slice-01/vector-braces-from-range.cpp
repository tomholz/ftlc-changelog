#include <array>
#include <cstdio>
#include <ranges>
#include <vector>
int main() {
    std::array<int, 3> a{1, 2, 3};
    std::vector<int> v{std::from_range, a};
    std::printf("%d %d\n", (int)v.size(), v[2]);
}
