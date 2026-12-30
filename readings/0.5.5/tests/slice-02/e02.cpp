#include <cstdio>
#include <type_traits>
using A = __remove_cv(const int);
using B = __remove_reference(int&);
template <class T> struct R { using type = __remove_cvref(T); };
template <class T> using P = __remove_pointer(T);
int main() { printf("%d %d %d %d\n", std::is_same_v<A, int>, std::is_same_v<B, int>, std::is_same_v<R<const int&>::type, int>, std::is_same_v<P<int*>, int>); }
