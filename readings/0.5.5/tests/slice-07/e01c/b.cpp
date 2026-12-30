#include <cstdio>
int from_a();
template <class T> int pick(T) { return 2; }
template <class T> int call(T t) { return pick(t); }
int main() { int x = 0; std::printf("%d %d %d\n", from_a(), pick(&x), call(&x)); }
