constexpr int apply(int (*f)(int), int x) { return f(x); }
constexpr int value = apply(nullptr, 3);
int main() { return value; }
