#include <string>
#include <vector>
int main() {
  std::string s = "hello"; std::vector<int> v{1, 2, 3}; (void)s; (void)v;
#if N == 1
  (void)v.size(3);
#elif N == 2
  v.clear(1);
#elif N == 3
  (void)s.front(1);
#elif N == 4
  (void)v.at(1, 2);
#elif N == 5
  (void)s.c_str(1);
#elif N == 6
  (void)s.substr(1, 2, 3);
#elif N == 7
  (void)s.find("l", 0, 1, 2);
#elif N == 8
  (void)s.substr(1, 2);
#endif
}
