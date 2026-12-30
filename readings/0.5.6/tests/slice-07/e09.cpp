// A copy that throws while vector::insert grows the storage: is the new storage given back?
#include <cstdio>
#include <new>
#include <sys/resource.h>
#include <vector>
struct T {
  char pad[1 << 20];
  static inline bool bad = false;
  T() {}
  T(const T&) { if (bad) throw 1; }
  T& operator=(const T&) { return *this; }
  ~T() {}
};
static T x;
int main() {
  rlimit r{2000000000, 2000000000};
  setrlimit(RLIMIT_AS, &r);
  std::vector<T> v(4);
  T::bad = true;
  int thrown = 0, no_memory = 0;
  for (int i = 0; i < 1000; i++) {
    try {
      v.insert(v.begin() + 1, x);
    } catch (int) {
      ++thrown;
    } catch (const std::bad_alloc&) {
      ++no_memory;
    }
  }
  std::printf("size %d, %s\n", (int)v.size(), no_memory ? "memory ran out" : "1000 rounds done");
}
