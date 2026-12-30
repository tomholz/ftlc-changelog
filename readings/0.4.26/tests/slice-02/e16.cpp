#include <cstdio>
#include <vector>
struct W { int n; W(std::vector<int> a, int b = 0) : n((int)a.size() + b) {} };
int f(std::vector<int> v) { return (int)v.size(); }
int f(W) { return -1; }
int main() { std::vector<int> v{1, 2, 3}; printf("%d\n", f({v})); }
