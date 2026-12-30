#include <cstdio>
int main() {
  const int n = 6;
  const void* p = (const void*)&(n);
  std::printf("%d\n", *(const int*)p);
}
