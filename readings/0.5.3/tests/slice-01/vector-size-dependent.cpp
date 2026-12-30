#include <cstdio>
template <class T, int N> struct V { typedef T type __attribute__((vector_size(N * sizeof(T)))); };
template <class T, int N> T sum(T x) {
    typedef T W __attribute__((vector_size(N * sizeof(T))));
    W w{};
    for (int i = 0; i < N; i++) w[i] = x + i;
    T s = 0;
    for (int i = 0; i < N; i++) s += w[i];
    return s;
}
int main() {
    V<float, 4>::type a{1, 2, 3, 4};
    std::printf("%g %d %d\n", a[3], (int)sizeof(V<double, 4>::type), sum<int, 8>(1));
}
