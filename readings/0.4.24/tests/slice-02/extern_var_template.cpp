#include <cstdio>
// A variable template declared 'extern' first and defined later in the same file.
template <class T> extern int width;
template <class T> int width = int(sizeof(T)) + 40;
int main() { std::printf("%d %d\n", width<char>, width<int>); }
