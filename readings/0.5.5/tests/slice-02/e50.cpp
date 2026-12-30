#include <cstdio>
struct S { int x = 1; template <class T> static constexpr int sz() { return sizeof(T); } template <class T> static constexpr int tw(T t) { return t * 2; }
  int go() { constexpr int a = sz<int>(); static_assert(tw(3) == 6); int arr[tw(2)]; return a + sizeof(arr); } };
struct D : S { int go2() { constexpr int k = tw(5); return k; } };
int main() { printf("%d %d\n", S().go(), D().go2()); }
