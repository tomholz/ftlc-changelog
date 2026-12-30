// A consteval call that is no constant expression inside a plain constexpr function is an error.
consteval int twice(int x) { return 2 * x; }
constexpr int f(int y) { return twice(y); }
int main() { return f(2) - 4; }
