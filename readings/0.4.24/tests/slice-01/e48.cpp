#include <cstdio>
struct S { operator char *() const { static char c[] = "x"; return c; } };
int f(const char *) { return 1; }
int f(char *) { return 2; }
int main() { std::printf("%d\n", f(S{})); }
