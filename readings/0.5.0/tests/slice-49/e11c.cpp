#include <cstdio>
#include <unordered_map>
struct P {
  operator std::pair<const int, int>() const { return {5, 6}; }
};
int main() {
  std::unordered_multimap<int, int> m;
  m.emplace(P());
  printf("%d\n", m.find(5)->second);
}
