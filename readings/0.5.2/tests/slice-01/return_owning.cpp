#include <cstdio>
#include <string>
#include <vector>
struct W { std::vector<int> v; W(std::vector<int> x) : v(std::move(x)) {} };
struct Z { std::string s; Z(std::string&& x) : s(std::move(x)) {} };
const int* before; const char* sb;
W make() { std::vector<int> l(100, 1); before = l.data(); return l; }
Z zmake() { std::string l(100, 'x'); sb = l.data(); return l; }
int main() { W w = make(); Z z = zmake(); std::printf("%d %d\n", (int)(w.v.data() == before), (int)(z.s.data() == sb)); }
