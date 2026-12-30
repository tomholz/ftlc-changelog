#include <cstdio>
#include <utility>
template <class... T> int cap(T... t) {
    int x = 10;
    auto g = [... x = t] { return (0 + ... + x); };
    return x + g();
}
template <class T> int nested(T n) {
    auto g = [](auto... n) { return [=](auto m) { return (m + ... + n); }(1); };
    return n + g(1, 2);
}
template <class T> int types(T) {
    using U = int;
    auto g = []<class... U>(U... u) { return int((0 + ... + sizeof(U))); };
    return int(sizeof(U)) + g('a', 'b');
}
template <class T> int vals(T) {
    const int I = 100;
    auto g = []<int... I>(std::integer_sequence<int, I...>) { return (0 + ... + I); };
    return I + g(std::make_integer_sequence<int, 4>());
}
int main() { std::printf("%d %d %d %d\n", cap(1, 2), nested(100), types(0), vals(0)); }
