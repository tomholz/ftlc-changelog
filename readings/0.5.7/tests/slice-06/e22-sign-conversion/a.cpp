#include <vector>
int main() {
  std::vector<int> v{1, 2, 3};
  unsigned long n = 2;
  auto i = v.begin() + n;
  i -= n;
  return *i - 1;
}
