#include <cstdio>
#include <ranges>
#include <vector>
using namespace std::ranges;
int main() {
    std::vector<int> v{1, 2, 3};
    subrange<std::vector<int>::iterator> r(v.begin(), v.end());
    dangling d; (void)d;
    std::printf("%d\n", (int)r.size());
}
