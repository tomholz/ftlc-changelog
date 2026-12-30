// std::function<T> with a T that is not a function type is an incomplete class that can be named.
#include <functional>
#include <cstdio>
#include <type_traits>
template <template <class> class W, class T> using Apply = W<T>;
int main() {
    Apply<std::function, int>* p = nullptr;
    std::printf("%d %d\n", p == nullptr, (int)std::is_same_v<Apply<std::function, int>, Apply<std::function, long>>);
}
