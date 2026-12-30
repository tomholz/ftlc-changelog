#include <cstdio>
#include <cstdlib>
#include <cstring>
static int frees, mallocs;
alignas(16) static char pool[1 << 20];
static size_t used;
extern "C" {
void* malloc(size_t n) { ++mallocs; void* p = pool + used; used += (n + 15) & ~size_t(15); return p; }
void free(void*) { ++frees; }
}
int main() {
  char* volatile src = const_cast<char*>("hello");
  char* s = strdup(src);
  int m = mallocs;
  bool in = s >= pool && s < pool + sizeof pool;
  int* volatile p = new int(1);
  int f = frees;
  delete p;
  std::printf("strdup uses the program's malloc %d (%d), delete calls the program's free %d\n", in, m, frees - f);
}
