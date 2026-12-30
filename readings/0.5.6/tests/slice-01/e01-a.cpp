#include <cstdio>
#include <vector>
int main() {
    int a[] = {3, 1, 2};
    std::vector<int> v(std::from_range, a);
    std::printf("%zu %d\n", v.size(), v[2]);
}
