#include <span>
#include <cstdio>
int main(int argc, char**) {
  int a[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  std::span<int> s(a, 3);
  std::printf("in range %d\n", (int)s.first(argc).size());
  std::fflush(stdout);
  std::printf("too long %d\n", (int)s.subspan(argc, 5).size());
}
