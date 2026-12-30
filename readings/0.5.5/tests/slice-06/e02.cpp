// co_return of a parenthesised parameter, and of a local that hides a reference parameter's name.
#include <coroutine>
#include <cstdio>
struct S {
    int c = 0, m = 0;
    S() = default;
    S(const S& o) : c(o.c + 1), m(o.m) {}
    S(S&& o) noexcept : c(o.c), m(o.m + 1) {}
};
struct Task {
    struct promise_type {
        bool moved = false;
        Task get_return_object() { return {std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_never initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void return_value(const S&) { moved = false; }
        void return_value(S&&) { moved = true; }
        void unhandled_exception() {}
    };
    std::coroutine_handle<promise_type> h;
    bool get() { bool b = h.promise().moved; h.destroy(); return b; }
};
Task plain(S p) { co_return p; }
Task paren(S p) { co_return (p); }
Task rref(S&& p) { co_return (p); }
Task lref(S& p) { co_return p; }
Task hides(S p, bool b) { if (b) { static S q; S& p = q; co_return p; } co_return p; }
int main() {
    S s;
    std::printf("plain %d\n", plain(S()).get());
    std::printf("paren %d\n", paren(S()).get());
    std::printf("rref %d\n", rref(S()).get());
    std::printf("lref %d\n", lref(s).get());
    std::printf("hides %d\n", hides(S(), true).get());
}
