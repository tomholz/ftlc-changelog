#include <cfenv>
#include <cmath>
#include <cstdio>
int main() {
  volatile double x = 0.7, y = 1.3;
  int modes[] = {FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
  for (int m : modes) {
    std::fesetround(m);
    double a = std::exp(x), b = std::sin(x), c = std::pow(x, y), d = std::log(y);
    std::fesetround(FE_TONEAREST);
    std::printf("%a %a %a %a\n", a, b, c, d);
  }
}
