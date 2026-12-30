#include <cstdio>
template <class T> struct Big { static_assert(sizeof(T) > 100, "too small"); T t; };
Big<int>* g = nullptr;
int main() {
    Big<char>* p = nullptr;
    std::printf("%d\n", g == nullptr && p == nullptr);
}
