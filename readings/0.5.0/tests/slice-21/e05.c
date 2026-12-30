#include <stdio.h>
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
#define A(x, ...) x #__VA_OPT__(v __VA_ARGS__)
#define B(x, ...) x+#__VA_OPT__(v __VA_ARGS__)
int main(void) {
    puts(XSTR(A(p, 1)));
    puts(XSTR(A(p)));
    puts(XSTR(B(p, 1)));
}
