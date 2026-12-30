#include <cstdio>
#include <vector>
#include <string>
template <class V> concept two = requires(V v) { v.operator[](1, 2); };
int main() { std::printf("%d %d\n", two<std::vector<int>>, two<std::string>); }
