#include <cstdio>
#include <string>
#include <vector>
struct Opt { int a = 0; int b = 0; };
struct E { int how; explicit E(Opt o) : how(o.a * 10 + o.b) {} E(int, int) : how(-1) {} };
struct H { E e; H() : e({4, 2}) {} };
struct EX { int how; explicit EX(int, int) : how(1) {} EX(Opt o) : how(2) {} EX(const EX&) = default; };
struct HX { EX e; HX() : e({4, 2}) {} };
struct VV { std::vector<std::vector<int>> v; std::vector<int> w; std::string s; VV() : v({{1, 2}, {3}}), w({5, 6, 7}), s({'a', 'b'}) {} };
int main() { VV x; printf("%d %zu %zu %s\n", H().e.how, x.v.size(), x.w.size(), x.s.c_str()); }
