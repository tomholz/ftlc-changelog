#include <cstdio>
template <class T> decltype(T{} + 1) v = 3;
template <> decltype(1) v<char> = 9;
template <class T> decltype(sizeof(T)) w = sizeof(T);
template <class T> decltype(sizeof(T)) w<T*> = 77;
int main() { std::printf("%d %d %d %d\n", v<int>, v<char>, int(w<int>), int(w<int*>)); }
