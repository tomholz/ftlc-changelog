#include <cstdio>
#include <utility>
template <class... T> int sum(T... t) { return (0 + ... + t); }
template <int... I, class... T> int pick(std::integer_sequence<int, I...>, T... t) { return sum(t...[I]...); }
template <int... I, class... T> int types(std::integer_sequence<int, I...>, T...) { return sum(sizeof(T...[I])...); }
int main() {
    std::printf("%d %d\n", pick(std::integer_sequence<int, 2, 0>{}, 1, 10, 100),
                types(std::integer_sequence<int, 1, 0>{}, 'a', 2, 3.0));
}
