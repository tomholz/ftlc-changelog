#include <complex>
#include <cstdio>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <variant>
static int live;
struct C { C() { ++live; } C(const C &) { ++live; } ~C() { --live; } };
int main(int argc, char **) {
    std::variant<int, char> v = argc;
    for (int i = 0; i < 5; ++i) {
        std::visit([](auto) { return std::function<void()>([c = C()] {}); }, v);
        std::visit([](auto) { return std::optional<C>(std::in_place); }, v);
        std::visit([](auto) { return std::map<int, C>{{1, C()}}; }, v);
    }
    std::printf("%d\n", live);
}
