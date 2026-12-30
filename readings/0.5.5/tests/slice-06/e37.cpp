// Operators for an enumeration and classes, called with an integer that converts to only one or none of them.
#include <cstdio>
enum class E { a = 1 };
struct B { explicit B(int) {} };
struct C { C(int*) {} };
int operator+(E, const B&) { return 100; }
int operator+(E, const C&) { return 200; }
int operator-(E, const C&) { return 200; }
struct F { F(double) {} };
int operator-(E, const F&) { return 300; }
template <class T> concept Adds = requires(T t) { t + 1; };
template <class T> concept Adds7 = requires(T t) { t + T(1); };
int main() { std::printf("%d %d %d\n", Adds<E>, Adds7<E>, E::a - 1); }
