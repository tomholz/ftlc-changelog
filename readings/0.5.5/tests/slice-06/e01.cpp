// The promise constructor of a lambda coroutine gets the closure object first.
#include <coroutine>
#include <cstdio>
#include <type_traits>
struct Task {
    struct promise_type {
        int got = 0;
        promise_type() { got = -1; }
        template <class F> promise_type(const F& f, int a) requires std::is_class_v<F> { got = 100 + a + (int)sizeof(f); }
        Task get_return_object() { return {got}; }
        std::suspend_never initial_suspend() noexcept { return {}; }
        std::suspend_never final_suspend() noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() {}
    };
    int v;
};
int main() {
    char x = 1;
    auto l = [x](int a) -> Task { (void)x; (void)a; co_return; };
    std::printf("%d\n", l(5).v);
}
