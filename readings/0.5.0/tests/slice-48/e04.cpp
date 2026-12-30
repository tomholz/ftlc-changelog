#include <cstdio>
#include <map>
#include <unordered_map>
struct Src { int a; operator std::pair<const int, int>() const { return {a, a * 10}; } };
int main() {
  std::map<int, int> m; std::unordered_map<int, int> u;
  m.insert(Src{1}); m.emplace(Src{2}); u.insert(Src{3}); u.emplace(Src{4});
  printf("%d %d %d %d\n", m[1], m[2], u[3], u[4]);
}
