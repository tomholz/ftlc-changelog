#include <coroutine>
#include <cstdio>
struct Task {
  struct promise_type {
    int from = 0;
    promise_type() = default;
    template <class L> promise_type(L& self, int n) : from(n + (int)sizeof(self)) {}
    Task get_return_object() { return {from}; }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_never final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}
  };
  int from;
};
int main() {
  int k = 5;
  auto l = [k](int) -> Task { (void)k; co_return; };
  std::printf("%d\n", l(100).from);
}
