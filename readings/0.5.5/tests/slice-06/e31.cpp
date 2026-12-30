// Argument-dependent lookup for a class that is only declared.
#include <cstdio>
struct Later;
template <class T> int call(T* p) { return pick(p); }
int pick(Later*) { return 7; }
int main() { std::printf("%d\n", call(static_cast<Later*>(nullptr))); }
