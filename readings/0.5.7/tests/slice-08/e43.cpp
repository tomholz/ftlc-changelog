#include <cstdio>
#include <valarray>
int f(int i) { return i + 1; }
double f(double d) { return d + 2; }
int main() {
  std::valarray<int> v{1, 2};
  std::valarray<int> r = v.apply(f);
  std::printf("%d %d\n", r[0], r[1]);
}
