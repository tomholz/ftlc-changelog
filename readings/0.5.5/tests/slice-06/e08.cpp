// Vectors with __int128 elements.
#include <cstdio>
typedef __int128 V1 __attribute__((vector_size(16)));
typedef unsigned __int128 V2 __attribute__((vector_size(32)));
int main() {
    V1 a = {5}, b = {7};
    V1 c = a * b + a;
    V2 u = {1, 2}, w = {2, 2};
    auto m = u == w;
    V2 s = u + w;
    std::printf("%d %d %d %d %d\n", (int)c[0], (int)m[0], (int)m[1], (int)s[0], (int)sizeof(V2));
}
