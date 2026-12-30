#include <cstdio>
#include <utility>
#include <vector>
template <class T> constexpr bool has_data = requires(T& t) { t.data(); };
int main() { std::printf("%d %d\n", has_data<std::vector<int>>, has_data<std::vector<bool>>); }
