// flat_set, shuffle and a coroutine with types of a namespace that has functions of the library's names.
#include <algorithm>
#include <coroutine>
#include <cstdio>
#include <flat_set>
#include <random>
#include <vector>
namespace app {
struct Item {
  int v;
  auto operator<=>(const Item&) const = default;
};
int calls = 0;
template <class A> void stable_sort(A, A) { ++calls; }
template <class A, class C> void stable_sort(A, A, C) { ++calls; }
template <class A> void iter_swap(A, A) { ++calls; }
template <class T> T* addressof(T& t) { ++calls; return &t; }
struct Task {
  struct promise_type {
    Task get_return_object() { return {}; }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_never final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}
  };
};
Task run(Item& i) { ++i.v; co_return; }
}
int main() {
  std::vector<app::Item> v{{3}, {1}, {2}};
  std::flat_set<app::Item> s(v.begin(), v.end());
  std::mt19937 g(1);
  std::shuffle(v.data(), v.data() + 3, g);
  app::run(v[0]);
  std::printf("%d %d %d\n", (int)s.size(), s.begin()->v, app::calls);
}
