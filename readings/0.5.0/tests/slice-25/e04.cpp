#include <cstdio>
#include <initializer_list>
#include <vector>
int from_const = 0, from_mutable = 0;
struct T {
    T() {}
    T(const T&) { ++from_const; }
    T(T&) { ++from_mutable; }
    T& operator=(const T&) { return *this; }
};
int main() {
    T a, b;
    std::initializer_list<T> il = {a, b};
    std::vector<T> v;
    from_const = from_mutable = 0;
    v = il;
    std::printf("%d %d\n", from_const, from_mutable);
}
