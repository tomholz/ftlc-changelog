#include <cstdio>
#include <map>
#include <set>
int main() { int a[] = {3, 1, 2}; std::set<int> s(std::from_range, a); std::pair<int,int> p[] = {{1,2}}; std::map<int,int> m(std::from_range, p); std::printf("%zu %zu\n", s.size(), m.size()); }
