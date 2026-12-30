#include <chrono>
#include <cmath>
#include <cstdio>
struct V { int x; };
V abs(V v) { return {v.x < 0 ? -v.x : v.x}; }
double round(double x, int digits) { return x + digits; }
int main() {
    std::chrono::milliseconds m(-1700);
    std::printf("%d %d %d %g\n", (int)abs(m).count(), (int)round<std::chrono::seconds>(m).count(), abs(V{-3}).x, round(1.5, 2));
}
