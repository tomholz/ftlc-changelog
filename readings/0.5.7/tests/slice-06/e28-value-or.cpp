#include <optional>
struct X { int v; explicit X(int v) : v(v) {} };
int main() { std::optional<X> o; return o.value_or(3).v - 3; }
