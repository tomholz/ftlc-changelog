#include <cstdio>
#include <vector>
struct N { operator int() const { return 1; } };
enum E { two = 2 };
int main() {
  std::vector<int> v{1, 2, 3, 4};
  auto b = v.begin();
  std::printf("%d %d %d %d %d %d %d\n", *(b + 1u), *(b + 2ll), *(b + (short)1), *(b + 3ull), *(1u + b), *(b + N()), b[two]);
}
