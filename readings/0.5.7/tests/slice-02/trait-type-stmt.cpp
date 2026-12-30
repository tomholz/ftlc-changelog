#include <cstdio>
enum E : short { e0 };
int main() {
    __remove_cv(const int) a = 1;
    __remove_reference(int&) b = 2;
    __remove_cvref(const int&) c = 3;
    __remove_pointer(int*) d = 4;
    __underlying_type(E) u = 5;
    printf("%d %d %d %d %d %zu\n", a, b, c, d, u, sizeof u);
}
