// Reversing through const iterators.
#include <algorithm>
#include <list>
#include <string>
int main() {
  const std::string v = "ab";
  std::reverse(v.begin(), v.end());
  return v[0] - 'a';
}
