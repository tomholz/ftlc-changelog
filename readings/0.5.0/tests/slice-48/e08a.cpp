#include <cstdio>
#include <unordered_set>
int main() {
  std::unordered_set<long> a, b;
  for (long i = 0; i < 6; i++) a.insert(i), b.insert(100 + i);
  const long* first = &*a.begin();
  a = b;
  printf("first element's node kept in place: %d, equal: %d\n", first == &*a.begin(), a == b);
}
