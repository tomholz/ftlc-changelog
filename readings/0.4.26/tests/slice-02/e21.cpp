#include <cstdio>
struct Shape { int k; };
namespace n {
template <class T> concept Shape = sizeof(T) > 1;
template <Shape T> int f(T) { return 1; }
int f(char) { return 2; }
}
int main() { printf("%d %d\n", n::f(1), n::f('a')); }
