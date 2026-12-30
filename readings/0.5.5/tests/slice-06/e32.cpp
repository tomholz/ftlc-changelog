// A global function hidden by one of the current namespace, for an argument of a std class type.
#include <cstdio>
#include <utility>
#include <vector>
using P = std::pair<int, int>;
struct C { C(P) {} C(std::vector<int>) {} };
int pick(P) { return 7; }
int pick(std::vector<int>) { return 8; }
namespace m { int pick(C) { return 3; } int g(P x) { return pick(x); } int h(std::vector<int> v) { return pick(v); } }
int main() { std::printf("%d %d\n", m::g(P{1, 2}), m::h({1})); }
