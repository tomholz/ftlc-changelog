#include <string>
#include <vector>
int main() {
  std::string s = "hello"; std::vector<int> v{1, 2, 3}; (void)s; (void)v;
#if N == 1
  int* p = v.begin(); (void)p;
#elif N == 2
  char* p = s.begin(); (void)p;
#elif N == 3
  std::vector<int>::iterator i = v.data(); (void)i;
#elif N == 4
  if (v.begin()) return 1;
#elif N == 5
  std::vector<int>::iterator i = v.begin(); (void)i;
#endif
}
