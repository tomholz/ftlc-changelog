#include <cstdio>
#include <vector>
struct V : std::vector<int> { using vector::vector; int get(int i) { return operator[](i); } int& last() { return operator[](size() - 1); } };
int main() { V v{1, 2, 3}; v.last() = 9; printf("%d %d\n", v.get(1), v.get(2)); }
