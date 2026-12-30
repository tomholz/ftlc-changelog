#include <cstdio>
#include <unordered_set>
int main() {
  std::unordered_set<int> s; for (int i = 0; i < 12; i++) s.insert(i);
  for (int i = 0; i < 12; i++) printf("%zu ", s.bucket(i));
  printf("\n"); for (int x : s) printf("%d ", x); printf("\n%zu\n", s.bucket_count());
}
