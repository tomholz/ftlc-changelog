#include <cstdio>
#include <cstddef>
#include <map>
#include <new>
#include <string>
#include <vector>
alignas(16) static char pool[1 << 22];
static size_t used;
static int calls;
extern "C" void* malloc(size_t n) {
  ++calls;
  void* p = pool + used;
  used += (n + 15) & ~size_t(15);
  return p;
}
extern "C" void free(void*) {}
static bool mine(const void* p) { return p >= pool && p < pool + sizeof pool; }
int main() {
  int* i = new int(7);
  std::vector<int> v(100, 3);
  std::string s(200, 'x');
  std::map<int, int> m;
  m[1] = 2;
  bool a = mine(i), b = mine(v.data()), c = mine(s.data()), d = mine(&*m.begin());
  std::printf("new %d vector %d string %d map %d\n", a, b, c, d);
  delete i;
}
