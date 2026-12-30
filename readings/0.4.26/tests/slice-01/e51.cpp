#include <cstdio>
#include <vector>
struct O { std::vector<int> v; };
struct Q { std::vector<int> v; int k = 4; };
struct Pt { int x, y; };
struct Seg { Pt a; Pt b; };
int main() { O o({1, 2, 3}); Q q({5, 6}); Seg* s = new Seg({1, 2}, {3, 4}); std::printf("%d %d %d %d\n", (int)o.v.size(), (int)q.v.size(), q.k, s->b.y); }
