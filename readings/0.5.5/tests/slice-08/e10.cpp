#include <cmath>
#include <cstdio>
#include <tuple>
int main() {
    std::tuple<double, int> a{1.0, 2};
    std::tuple<float, long> b{NAN, 2};
    std::printf("%d%d%d%d\n", int(a <= b), int(a >= b), int(a < b), int(a > b));
}
