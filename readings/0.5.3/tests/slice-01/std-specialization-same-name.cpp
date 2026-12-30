#include <cstdio>
#include <functional>
#include <vector>
template <class T> struct hash { static constexpr int own = 1; };
struct K {}; template <class T> struct P {};
namespace std {
template <> struct hash<K> { size_t operator()(const K&) const { return 5; } };
template <class T> struct hash<P<T>> { size_t operator()(const P<T>&) const { return 6; } };
}
int main() { std::printf("%d %d %d\n", (int)std::hash<K>()(K()), (int)std::hash<P<int>>()(P<int>()), ::hash<int>::own); }
