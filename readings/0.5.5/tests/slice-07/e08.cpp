#include <cstdio>
#include <type_traits>
#include <utility>
struct Part {
    Part() = default;
    Part& operator=(const Part&) = delete;
    template <class T> Part& operator=(T&&) { ++n; return *this; }
    int n = 0;
};
struct ByBase : Part {};
struct ByField { Part p; };
int main() {
    std::printf("%d %d\n", int(std::is_move_assignable_v<ByBase>), int(std::is_move_assignable_v<ByField>));
}
