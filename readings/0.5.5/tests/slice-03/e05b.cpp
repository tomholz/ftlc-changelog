#include <cstdio>
#include <initializer_list>
struct D { int v; ~D() { std::printf("~%d ", v); } };
struct T { int v; T(int n) : v(n) {} ~T() { std::printf("~T%d ", v); } const int* p() const { return &v; } };
D make(int n) { return D{n}; }
int main() {
    D a{1};
    for (const auto& d : {a, make(2)}) std::printf("[%d] ", d.v);
    std::puts("");
    try {
        for (const D& d : {D{3}, D{4}}) { std::printf("[%d] ", d.v); throw 1; }
    } catch (int) { std::puts("caught"); }
    for (int n : {*T(5).p(), *T(6).p()}) std::printf("[%d] ", n);
    std::puts("end");
}
