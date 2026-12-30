#include <cstdio>
template <class T, int N> void kind(T (&)[N]) { puts("mutable"); }
template <class T, int N> void kind(const T (&)[N]) { puts("const"); }
template <class T> struct Box { T v; int w[3]; volatile int* p; int f(int a[2]) { return a[0]; } };
template <class T> struct Out { static const Box<T> arr[2]; };
template <class T> const Box<T> Out<T>::arr[2] = {{1}, {2}};
extern const Box<char> e[2];
const Box<char> e[2] = {{'a'}, {'b'}};
int main() { const Box<int> a[2] = {{1}, {2}}; kind(a); const Box<long> b[1][2] = {}; kind(b[0]); kind(Out<short>::arr); kind(e); }
