#include <cstdio>
struct D { int id; ~D() { std::printf("~%d ", id); } };
template <class T> constexpr auto f(T x) { D d{2}; for (int i = 0; i < 1; ++i) { D e{3}; if (x) return x; } return T(0); }
int main() {
    D a{0};
    { D b{1}; { D c{4}; int r = f(5); std::printf("r%d ", r); } }
    std::printf("end ");
}
