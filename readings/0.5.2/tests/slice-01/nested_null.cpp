#include <cstdio>
#include <string>
#include <vector>
template <class T> requires(sizeof(T) > 4) struct Big { struct I { int v; }; };
template <class T> auto f(int) -> typename Big<T>::I { return {}; }
template <class T> int f(...) { return 2; }
template <class T> concept HasI = requires { typename Big<T>::I; };
template <class T> concept Decl = requires { Big<T>::I(); (typename Big<T>::I*)nullptr; };
template <class T> constexpr bool vec = requires { typename std::vector<T&>::iterator; };
int main() { std::printf("%d %d %d %d\n", f<char>(0), (int)HasI<char>, (int)Decl<char>, (int)HasI<long>); }
