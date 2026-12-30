#include <cstdio>
int from_a();
template <class T> int pick(const T&) { return 2; }
int main() { std::printf("%d %d\n", from_a(), pick(1)); }
