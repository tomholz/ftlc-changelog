#include <algorithm>
#include <cstdio>
#include <deque>
#include <string>
#include <vector>
int main() {
  std::vector<int> v{5, 3, 1};
  std::string s = "abcd";
  std::string r(s.rbegin(), s.rend());
  r.assign(s.crbegin(), s.crend() - 1);
  std::sort(v.begin(), v.end());
  std::printf("%s %d %d\n", r.c_str(), v[0], int(std::find(v.begin(), v.end(), 5) - v.begin()));
  std::vector<int>::const_reverse_iterator i = v.rbegin();
  std::reverse_iterator<std::vector<int>::const_iterator> j = i;
  std::printf("%d %d\n", *j, i == j);
}
