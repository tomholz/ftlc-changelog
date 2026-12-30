#include <stdio.h>
extern int a[];
int a[0];
struct E {};
extern struct E e[];
struct E e[4];
int b[] = {};
int main(void) { printf("%d %d %d\n", (int)sizeof a, (int)(sizeof e), (int)sizeof b); }
