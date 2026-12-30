int f(int x) { [[assume(x > not_declared)]]; return x; }
int main() { return f(0); }
