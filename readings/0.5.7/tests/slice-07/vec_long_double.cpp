#include <iostream>
typedef long double V __attribute__((vector_size(32)));
int main() {
  V a = {1.5L, 2.5L};
  a[1] = 4;
  V b = -a;
  std::cout << (double)b[0] << ' ' << (double)b[1] << ' ' << sizeof(V) << '\n';
}
