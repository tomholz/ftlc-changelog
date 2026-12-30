#include <cstdio>
struct Any { template <class T> Any(const T&) {} };
struct Y { int v; };
struct Z { int v; };
bool operator==(const Y& a, const Z& b) { return a.v == b.v; }
bool operator!=(Any, Any) { return true; }
int main() { Y y{1}; Z z{1}; std::printf("%d\n", z == y); }
