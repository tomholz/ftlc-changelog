#include <cstdio>
#include <vector>
struct Del : std::vector<int> { void push_back(int) = delete; void clear() = delete; };
struct B { void push_back(int) = delete; };
struct Amb : std::vector<int>, B {};
template <class T> void f() { printf("%d%d ", requires(T d) { d.push_back(1); }, requires(T d) { d.clear(); }); }
int main() { f<Del>(); f<Amb>(); puts(""); }
