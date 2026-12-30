#include <cstdio>
struct V { V() { std::puts("V"); } ~V() { std::puts("~V"); } };
struct D : virtual V {
    D(int) { std::puts("D"); }
    ~D() { std::puts("~D"); }
    D() : D(1) { std::puts("deleg"); throw 1; }
};
struct E : D { E() { std::puts("E"); } ~E() { std::puts("~E"); } };
int main() {
    try { D d; } catch (int) { std::puts("c1"); }
    try { E e; } catch (int) { std::puts("c2"); }
}
