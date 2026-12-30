// A range of const int* into a vector of int*: rejected by both, the message differs.
#include <vector>
int main() {
  const int n = 5;
  const int* x[1] = {&n};
  std::vector<int*> v(x, x + 1);
  return (int)v.size() - 1;
}
