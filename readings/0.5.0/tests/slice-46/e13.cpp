#include <cstdio>
#include <vector>
struct Fixed {
  int v;
  Fixed(int x) : v(x) {}
  Fixed(const Fixed&) = delete;
  Fixed& operator=(const Fixed&) = delete;
  ~Fixed() { v = 0; }
};
int main() {
  int a[] = {1, 2, 3};
  std::vector<Fixed> v(a, a + 3);
  std::printf("%zu %d\n", v.size(), v[0].v + v[1].v + v[2].v);
}
