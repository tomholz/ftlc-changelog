// Conversion function templates defined outside the class: const written after the type, and two with different heads.
#include <cstdio>
#include <type_traits>
struct S {
    int i = 5;
    template <class T> operator T const*() const;
    template <class T> requires (sizeof(T) == 1) explicit operator T() const;
    template <class T> requires (sizeof(T) == 8) explicit operator T() const;
};
template <class U> S::operator const U*() const { return reinterpret_cast<const U*>(&i); }
template <class T> requires (sizeof(T) == 8) S::operator T() const { return T(80); }
template <class T> requires (sizeof(T) == 1) S::operator T() const { return T(10); }
int main() { S s; const int* p = s; std::printf("%d %d %d\n", *p, (int)static_cast<char>(s), (int)static_cast<double>(s)); }
