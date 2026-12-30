#include <cstdio>
#include <initializer_list>
int live = 0;
struct D { int v; ~D() { --live; std::printf("~%d ", v); } };
struct T { int v; T(int n) : v(n) { std::printf("T%d ", n); } ~T() { std::printf("~T%d ", v); } };
int boom(const T& t) { if (t.v == 2) throw 7; return t.v; }
D dd(const T& t) { return D{boom(t)}; }
int main() {
    try {
        for (int n : {boom(T(1)), boom(T(2))}) std::printf("[%d] ", n);
    } catch (int) { std::puts("caught"); }
    try {
        for (const D& d : {dd(T(1)), dd(T(2))}) std::printf("[%d] ", d.v);
    } catch (int) { std::puts("caught"); }
}
