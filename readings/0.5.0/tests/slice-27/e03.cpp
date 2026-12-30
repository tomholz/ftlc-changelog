// A default argument added by the out-of-class definition of a constructor makes it a converting constructor.
#include <cstdio>
struct From {};
struct To { To(const From&, int); int v; };
template <class T> int g(T, To) { return 1; }
template <class T> int g(T, ...) { return 2; }
int before() { return g(0, From{}); }
To::To(const From&, int k = 5) : v(k) {}
int after() { return g(0, From{}); }
int main() { std::printf("%d %d\n", before(), after()); }
