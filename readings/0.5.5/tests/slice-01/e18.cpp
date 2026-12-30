#include <cstdio>
struct T { char big[64]; };
struct S {
    int T;
    auto size() const -> decltype(T + 0) { return T; }
    int arr[sizeof(T)];
};
int main() { std::printf("%d\n", int(sizeof(S))); }
