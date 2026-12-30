#include <cstdio>
#include <functional>
#include <map>
#include <unordered_set>
struct S { int v; };
using U = std::unordered_set<S>;
typedef std::less<S> L;
using M = std::map<S, int>;
template <> struct std::hash<S> { std::size_t operator()(const S& s) const { return s.v; } };
template <> struct std::less<S> { bool operator()(const S& a, const S& b) const { return a.v > b.v; } };
bool operator==(const S& a, const S& b) { return a.v == b.v; }
int main() { U u; u.insert({3}); u.insert({3}); M m{{{1}, 10}, {{2}, 20}}; std::printf("%d %d %d\n", (int)u.size(), m.begin()->second, L()({1}, {2})); }
