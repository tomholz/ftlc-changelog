#include <initializer_list>
#include <cstdio>
int main() { for (double x : {1, 2}) printf("%g\n", x / 2); for (long x : {1u, 4294967295u}) printf("%ld\n", x); }
