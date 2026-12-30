#include <cstdio>
#include <type_traits>
#include <unordered_set>
struct NotIterator {};
int main() {
  printf("%d\n", std::is_constructible_v<std::unordered_set<int>, NotIterator, NotIterator>);
}
