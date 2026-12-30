// A program's function has the name of a C library function whose header is not included.
#include <cstdio>
int index(int a) { return a + 1; }
template <class T> concept Usable = requires(T t) { index; };
template <class T> auto pick(T, int) -> decltype(static_cast<decltype(index)*>(nullptr), 1) { return 1; }
template <class T> int pick(T, long) { return 2; }
int main() { std::printf("%d %d %d\n", index(1), int(Usable<int>), pick(1, 0)); }
