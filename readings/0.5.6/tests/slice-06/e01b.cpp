#include <vector>
int main() {
  std::vector<int> v{1, 2};
  int* p = v.begin();
  return *p - 1;
}
