#include <vector>
#include <string>
int main() {
  std::string s = "abc";
  std::vector<int> v{1, 2};
  const char* p = s.begin();
  int* q = v.begin();
  return !(*p == 'a' && *q == 1);
}
