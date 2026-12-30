#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
int cmp(const void* a, const void* b) { return *(const int*)a - *(const int*)b; }
int main() {
  std::map<std::string, int> m;
  for (int i = 0; i < 500; i++) m[std::to_string((i * 7919) % 503)] = i;
  int a[] = {3, 1, 2};
  qsort(a, 3, sizeof a[0], cmp);
  printf("%d %d\n", (int)m.size(), a[0]);
}
