// A constexpr recursion with many repeated calls.
constexpr int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
static_assert(fib(40) == 102334155);
int main() {}
