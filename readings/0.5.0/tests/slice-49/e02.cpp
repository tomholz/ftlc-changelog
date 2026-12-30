#include <cstdio>
#include <unordered_map>
static int from_const, from_other;
struct V {
  V() {}
  V(const V&) { from_const++; }
  V(V&) { from_other++; }
  V& operator=(const V&) { return *this; }
};
int main() {
  std::unordered_map<int, V> a;
  a[1]; a[2]; a[3];
  from_const = from_other = 0;
  std::unordered_map<int, V> b(a);
  printf("%d elements: const copies %d, non-const copies %d\n", (int)b.size(), from_const, from_other);
}
