// Explicit specialization of a variable template with a parenthesized initializer.
#include <cstdio>
template <class T> int v = 1;
template <> int v<int>(5);
int main() { std::printf("%d %d\n", v<char>, v<int>); }
