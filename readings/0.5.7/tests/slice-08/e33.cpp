#include <atomic>
#include <cstdio>
template <class T> constexpr bool can = requires(std::atomic_ref<T> a, T t) { a.fetch_and(t); };
int main() { std::printf("%d %d %d\n", can<int>, can<double>, can<bool>); }
