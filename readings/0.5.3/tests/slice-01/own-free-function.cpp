#include <algorithm>
#include <cstdio>
#include <deque>
#include <unordered_map>
#include <vector>
namespace app {
int calls = 0;
struct X { int v; X(int v) : v(v) {} X(const X& o) : v(o.v) {} ~X() {} X& operator=(const X&) = default; };
void free(X*) { ++calls; }
void free(X**) { ++calls; }
}
int main() {
    { std::vector<app::X> v; for (int i = 0; i < 20; i++) v.push_back(i); v.insert(v.begin(), 30, app::X(1)); v.reserve(200);
      std::stable_sort(v.begin(), v.end(), [](const app::X& a, const app::X& b) { return a.v < b.v; }); }
    { std::deque<app::X> d; for (int i = 0; i < 2000; i++) d.push_back(i); for (int i = 0; i < 1999; i++) d.pop_front(); d.clear(); }
    std::printf("%d\n", app::calls);
}
