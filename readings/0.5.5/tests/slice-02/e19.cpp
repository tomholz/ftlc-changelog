#include <cstdio>
#include <vector>
template <class T> struct M { using V = std::vector<T>; struct K { T t; }; int operator()(K k, const V& v); M(K); T s; int put(typename M::K); };
template <class T> int M<T>::operator()(K k, const V& v) { return k.t + v[0]; }
template <class T> M<T>::M(K k) : s(k.t) {}
template <class T> int M<T>::put(typename M::K k) { return k.t; }
struct N : std::vector<int> { using vector::vector; int g(size_type, const_iterator); };
int N::g(size_type n, const_iterator i) { return (int)n + *i; }
int main() { M<int> m({1}); N n{7}; printf("%d %d %d %d\n", m({2}, {3}), m.s, m.put({4}), n.g(1, n.begin())); }
