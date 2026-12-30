// Lookup in a class that derives from std::vector or std::string: a name of its own hides the library's.
#include <string>
#include <vector>
struct V : std::vector<int> { void push_back(const char*) {} };
template <class T> concept Pushes = requires(T t) { t.push_back(1); };
struct Other { int size() const { return 5; } };
struct Two : std::vector<int>, Other {};
template <class T> concept HasSize = requires(T t) { t.size(); };
struct Mid : std::string { void append(int, int, int) {} };
struct Low : Mid {};
template <class T> concept Appends = requires(T t) { t.append("x"); };
#include <cstdio>
int main() { std::printf("%d %d %d\n", Pushes<V>, HasSize<Two>, Appends<Low>); }
