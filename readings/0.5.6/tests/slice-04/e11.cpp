#include <cmath>
#include <cstdio>
float fabs(float x) { return x + 100; }
int main() {
  volatile float f = 4;
  printf("%g %g\n", (double)::fabs((float)f), (double)std::fabs((float)f));
}
