#include <type_traits>
struct B { int b = 1; };
struct D : B { D() = default; D(const B&) {} int d = 2; };
int main() { B b; D d; bool c = true; static_assert(std::is_same_v<std::remove_cvref_t<decltype(c ? static_cast<const B&>(b) : D())>, B>); auto r = c ? static_cast<const B&>(b) : D(); return r.b - 1; }
