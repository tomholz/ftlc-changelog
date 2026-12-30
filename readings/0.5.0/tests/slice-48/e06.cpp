#include <cstdio>
#include <unordered_set>
#include <vector>
int main() {
  std::vector<int> v(1000000, 7);
  std::unordered_set<int> a, b(v.begin(), v.end());
  a.insert_range(v);
  printf("sizes %zu %zu; insert_range: more than 1000 buckets %d; constructor: more than 100000 buckets %d\n", a.size(), b.size(), a.bucket_count() > 1000, b.bucket_count() > 100000);
}
