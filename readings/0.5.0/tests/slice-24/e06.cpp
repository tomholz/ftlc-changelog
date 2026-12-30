struct A { int v; };
struct B { int v; };
constexpr int peek(const A* a) { return reinterpret_cast<const B*>(a)->v; }
constexpr A a{7};
constexpr int value = peek(&a);
int main() { return value - 7; }
