// The same for insert in the middle and for void* to int*.
#include <cstdio>
#include <vector>
int main() {
  int n = 5;
  void* x[1] = {&n};
  std::vector<int*> v;
  v.insert(v.end(), x, x + 1);
  std::printf("%d\n", *v[0]);
}
