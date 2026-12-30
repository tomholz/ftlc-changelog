// A constrained function template of the class's own hides std::vector's function also when it does not fit.
#include <cstdio>
#include <vector>
struct V : std::vector<int> { template <class T> requires (sizeof(T) == 1) void push_back(T) {} };
template <class T, class A> concept Pushes = requires(T t, A a) { t.push_back(a); };
int main() { std::printf("%d %d\n", Pushes<V, char>, Pushes<V, int>); }
