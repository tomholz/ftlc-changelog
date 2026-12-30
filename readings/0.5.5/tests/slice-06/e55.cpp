// A function template specialisation that is named only in unevaluated operands is not instantiated.
#include <cstdio>
template <class T> int bad(T) { static_assert(sizeof(T) == 0); return T::none; }
template <class F> char take(F);
template <class T> auto probe(T) -> decltype(take(&bad<T>)) { return 'y'; }
int main() { std::printf("%d %d %c\n", (int)sizeof(take(bad<int>)), (int)sizeof(take(&bad<char>)), probe(1L)); }
