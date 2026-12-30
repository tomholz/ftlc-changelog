#include <cstdio>
#include <unordered_set>
int main() {
  std::unordered_set<int> s;
  s.max_load_factor(0.01f);
  s.insert(1);
  printf("load factor within the maximum: %d\n", s.load_factor() <= s.max_load_factor());
}
