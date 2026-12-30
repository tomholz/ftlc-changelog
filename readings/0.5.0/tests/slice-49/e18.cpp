#include <cstdio>
#include <cstring>
#include <new>
int main() {
  void* (*get)(std::size_t) = &operator new;
  void (*put)(void*) = &operator delete;
  unsigned char* p = (unsigned char*)get(4000);
  memset(p, 0xff, 4000);
  asm volatile("" : : "r"(p) : "memory");
  put(p);
  unsigned char* q = (unsigned char*)get(4000);
  asm volatile("" : : "r"(q) : "memory");
  int nonzero = 0;
  for (int i = 2000; i < 3000; i++) nonzero += q[i] != 0;
  printf("block is cleared: %d\n", nonzero == 0);
  put(q);
}
