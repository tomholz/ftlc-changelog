#include <cstdio>
struct L { int a; };
struct M { M(int); ~M(); };
int main() { std::printf("%d %d %d\n", __is_literal_type(int), __is_literal_type(L), __is_literal_type(M)); }
