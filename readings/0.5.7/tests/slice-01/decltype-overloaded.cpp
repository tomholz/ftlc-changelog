int f(int); int f(double);
using T = decltype(f);
int main() { return 0; }
