// Conversion of a class object to a const scalar or enumeration type.
#include <cstdio>
enum class E { a, b };
struct S { operator E() const { return E::b; } operator int() const { return 4; } };
struct T { template <class X> operator X() const { return X(1); } };
int main() {
    const E e = static_cast<const E>(S{}); const int i = static_cast<const int>(S{}); const E t = T{}; 
    const int& r = T{}; const E& s = S{};
    std::printf("%d %d %d %d %d\n", (int)e, i, (int)t, r, (int)s);
}
