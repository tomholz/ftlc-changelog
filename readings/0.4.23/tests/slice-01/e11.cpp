#include <cstdio>
#include <type_traits>
template <class T, auto A> struct Box { T t; Box(T x) : t(x) {} static constexpr int size = sizeof(A); };
template <class T> using CharBox = Box<T, 'a'>;
int main() {
  CharBox b(5);
  std::printf("%d %d\n", b.size, (int)std::is_same_v<decltype(b), Box<int, 'a'>>);
}
