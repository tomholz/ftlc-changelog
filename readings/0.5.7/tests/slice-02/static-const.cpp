#include <cstdio>
struct P { int x, y; };
template <const P* Q> int get() { return Q->x; }
int main() {
    static const P p = {7, 2};
    static const int arr[3] = {1, 2, 3};
    static const double d = 1.5;
    printf("%d %d %d %d\n", get<&p>(), __builtin_constant_p(arr[1]), __builtin_constant_p(d), __builtin_constant_p(p.y));
}
