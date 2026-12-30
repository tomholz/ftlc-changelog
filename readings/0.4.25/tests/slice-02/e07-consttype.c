#include <stdio.h>
int main(void) { const char* s = "x"; const char* const* p = &s; printf("%d %d\n", s, p); }
