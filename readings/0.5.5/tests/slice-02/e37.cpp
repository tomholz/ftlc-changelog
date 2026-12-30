#include <cstdio>
#include <vector>
#include <string>
struct B : std::vector<int> { };
struct D : B { int size() const { return 100 + (int)B::size(); } void add(int x) { B::push_back(x); } int at0() { return B::at(0); } };
int main() { D d; d.add(4); printf("%d %d\n", d.size(), d.at0()); }
