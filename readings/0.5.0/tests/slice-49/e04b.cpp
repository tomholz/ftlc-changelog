#include <cstdio>
#include <type_traits>
#include <unordered_map>
int main() {
  using M = std::unordered_map<int, int>;
  printf("%d %d\n", std::is_convertible_v<M::local_iterator, M::const_local_iterator>,
         std::is_convertible_v<M::const_local_iterator, M::local_iterator>);
}
