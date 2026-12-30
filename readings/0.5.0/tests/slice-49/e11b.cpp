#include <cstdio>
#include <unordered_map>
struct P {
  operator std::pair<const int, int>() const { return {5, 6}; }
};
int main() {
  std::unordered_map<int, int> m;
  m.emplace(P());
  printf("%d\n", m[5]);
}
