#include <cstdio>
#include <type_traits>
#include <unordered_set>
struct NotIterator {};
struct H {
  int salt;
  H(int s = 0) : salt(s) {}
  std::size_t operator()(int v) const { return v ^ salt; }
};
int main() {
  using S = std::unordered_set<int>;
  printf("%d\n", std::is_constructible_v<S, NotIterator, NotIterator>);
  std::unordered_set<int, H> s(8, 8);
  printf("%d %d\n", (int)s.size(), s.hash_function().salt);
}
