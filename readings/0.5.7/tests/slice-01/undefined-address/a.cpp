int f(); int g(int (*p)()) { return p != nullptr; } int main(int c, char**) { static int (*p)() = c > 5 ? f : nullptr; return g(p); }
