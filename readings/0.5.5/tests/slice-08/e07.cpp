#include <algorithm>
#include <cstdio>
#include <vector>
int main() {
    std::vector<int> v(1000, 1), s(100, 1);
    s[99] = 2;
    long calls = 0;
    auto r = std::find_end(v.begin(), v.end(), s.begin(), s.end(), [&](int a, int b) { return ++calls, a == b; });
    std::printf("%d %ld\n", int(r == v.end()), calls);
}
