#include <stddef.h>
struct S { int a; int b : 3; };
int main(void) { return (int)offsetof(struct S, b) * 0; }
