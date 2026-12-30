#include <cstdio>
#include <type_traits>
#include <unordered_set>
int main() {
  std::unordered_set<int> s{1, 2, 3};
  std::size_t b = s.bucket(1);
  int n = 0;
  for (auto i = s.begin(b); i != s.cend(b); ++i) n++;
  printf("%d\n", n == (int)s.bucket_size(b));
}
