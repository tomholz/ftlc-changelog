// std::visit on a variant left without a value by a throwing constructor of a large type.
#include <cstdio>
#include <variant>
struct Big { int a[100]; Big(int) { throw 1; } };
int main() {
    std::variant<int, Big> v;
    try { v.emplace<1>(1); } catch (int) {}
    std::printf("%d\n", v.valueless_by_exception());
    try { std::visit([](auto&) { std::puts("visited"); }, v); }
    catch (const std::bad_variant_access&) { std::puts("bad_variant_access"); }
}
