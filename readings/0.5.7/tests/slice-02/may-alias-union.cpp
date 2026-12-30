#include <cstdio>
typedef union __attribute__((may_alias)) { int i; float f; } U;
union V { int i; short s[2]; } __attribute__((may_alias));
typedef union { int i; float f; } __attribute__((__may_alias__)) W;
int main() { float x = 1.0f; U* u = (U*)&x; V* v = (V*)&x; W* w = (W*)&x; printf("%x %x %x\n", u->i, v->i, w->i); }
