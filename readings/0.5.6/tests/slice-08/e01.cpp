#include <vector>
#include <string>
#include <type_traits>
#include <cstdio>
int f(int*) { return 1; }
int f(std::vector<int>::iterator) { return 2; }
int main() {
  std::vector<int> v{1, 2};
  std::printf("%d %d %d %d\n", f(v.begin()), f(v.data()),
    (int)std::is_pointer<std::string::iterator>::value, (int)std::is_pointer<std::vector<int>::const_iterator>::value);
}
