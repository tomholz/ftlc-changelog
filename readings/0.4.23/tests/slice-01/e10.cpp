#include <cstdio>
template <auto A, class T> struct V {};
template <class T> struct Q { static constexpr int k = 0; };
template <class T> struct Q<V<1, T>> { static constexpr int k = 1; };
template <class T> struct Q<V<1L, T>> { static constexpr int k = 2; };
template <class T> int h(V<'a', T>) { return 1; }
template <class T> int h(V<97, T>) { return 2; }
int main() {
  std::printf("%d %d %d ", Q<V<1, int>>::k, Q<V<1L, int>>::k, Q<V<1u, int>>::k);
  std::printf("%d %d\n", h(V<'a', int>{}), h(V<97, int>{}));
}
