// std::vector and std::string subscripted with objects of class types that convert in several ways.
#include <cstdio>
#include <string>
#include <vector>
struct T { int i; template <class X> operator X() const { return X(i); } };
enum E { e2 = 2 };
struct F { operator E() const { return e2; } };
struct G { operator double() const { return 1.5; } };
template <class I> concept Vec = requires(std::vector<int> v, I i) { v[i]; };
template <class I> concept Str = requires(std::string s, I i) { s[i]; };
int main() {
    std::vector<int> v{1, 2, 3}; std::string s = "abc";
    std::printf("%d%d%d %d%d%d\n", Vec<T>, Vec<F>, Vec<G>, Str<T>, Str<F>, Str<G>);
#ifndef NO_USE
    std::printf("%d %c %d %c %d %c\n", v[T{1}], s[T{1}], v[F{}], s[F{}], v[G{}], s[G{}]);
#endif
}
