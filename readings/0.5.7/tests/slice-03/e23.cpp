#include <variant>
struct Vis { int operator()(int) { return 1; } long operator()(double) { return 2; } };
int main() { std::variant<int, double> v(2.0); return (int)std::visit(Vis{}, v); }
