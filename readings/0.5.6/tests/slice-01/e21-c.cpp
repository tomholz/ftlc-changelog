#include <cstdio>
struct D { int id; ~D() { std::printf("~%d ", id); } };
template <class T> int vt = [] { D d{3}; for (;;) { D e{4}; break; } return 1; }();
template <class T> struct S { int m = [] { D d{5}; { D e{6}; return 2; } }(); static int g(int k = ({ D q{7}; 3; })) { return k; } };
int main() {
    D a{0};
    { D b{1}; { D c{2}; try { D t{8}; std::printf("%d ", vt<int> + S<int>{}.m + S<int>::g()); throw 1; } catch (int) { std::printf("c "); } } }
    std::printf("end ");
}
