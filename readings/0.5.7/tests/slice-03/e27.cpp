#include <cstdio>
#include <functional>
#include <vector>
template <class T, class U> int h(const std::vector<U>&) { return 1; }
template <class T> int h(long) { return 2; }
struct Deriv : std::vector<int> {};
struct ToVec { operator std::vector<int>() const { return {}; } };
template <class T> int k(const std::vector<T>&) { return 3; }
template <class T, class U> int k(const std::vector<U>&, int = 0) { return 4; }
int main() { std::printf("%d %d %d\n", h<int>(5), h<int>(Deriv{}), k<int>(ToVec{})); }
