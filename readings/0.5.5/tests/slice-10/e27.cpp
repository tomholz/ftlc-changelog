#include <algorithm>
#include <iostream>
int copies;
struct Sum {
  int n = 0;
  Sum() = default;
  Sum(const Sum& o) : n(o.n) { ++copies; }
  Sum(Sum&& o) : n(o.n) {}
  Sum& operator=(const Sum&) = default;
  void operator()(int x) { n += x; }
};
int main() {
  int a[] = {1, 2, 3};
  int* p = a;
  int x = std::ranges::for_each(p, p + 3, Sum()).fun.n;
  std::cout << x << " copies " << copies;
  copies = 0;
  x = std::ranges::for_each(a, Sum()).fun.n;
  std::cout << " range " << x << " copies " << copies;
  copies = 0;
  x = std::ranges::for_each_n(p, 2, Sum()).fun.n;
  std::cout << " n " << x << " copies " << copies << "\n";
}
