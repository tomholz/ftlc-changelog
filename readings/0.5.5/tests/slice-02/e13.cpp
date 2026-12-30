#include <cstdio>
#include <vector>
struct V : std::vector<int> { using std::vector<int>::vector; };
int first(V::const_iterator it, V::size_type n) { return *it + (int)n; }
int main() { V v{1, 2, 3}; V::size_type n(2); V::iterator it(v.begin()); printf("%d %d\n", first(v.begin(), n), *it); }
