#include <cstdio>
#include <unordered_set>
#include <vector>
int main() {
  std::vector<int> v(1000, 7);
  std::unordered_set<int> s;
  s.insert(v.begin(), v.end());
  printf("room made for the whole range first: %d\n", s.bucket_count() >= 1000);
}
