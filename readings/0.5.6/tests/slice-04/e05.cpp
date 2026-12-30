#include <cstdio>
#include <string>
struct W { std::string __base; };
template <class T> void f() { puts(requires(T w) { w.size(); } ? "has size" : "no size"); }
int main() { f<W>(); }
