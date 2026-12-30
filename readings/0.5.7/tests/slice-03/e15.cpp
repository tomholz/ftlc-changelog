#include <cstdio>
struct V { V() { std::puts("V"); } ~V() { std::puts("~V"); } };
struct T { T(int k) { std::puts("T"); if (k) throw k; } ~T() { std::puts("~T"); } };
struct U : T { U() : T(1) {} };
struct D : virtual V, virtual U {};
struct G : D { G() { std::puts("G"); } };
struct H { D d; };
int main() {
    try { G g; } catch (int n) { std::puts("c1"); }
    try { H h{}; } catch (int n) { std::puts("c2"); }
    try { D* d = new D[2]; (void)d; } catch (int n) { std::puts("c3"); }
}
