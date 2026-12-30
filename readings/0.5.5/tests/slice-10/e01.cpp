#include <span>
#include <cstdio>
int main(int argc, char**) {
  int a[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  std::span<int> s(a, 3);
  std::printf("in range %d\n", s[argc]);
  std::fflush(stdout);
  std::printf("past the end %d\n", s[argc + 3]);
}
