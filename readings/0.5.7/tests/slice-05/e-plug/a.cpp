struct S { int a; };
void f(int);
[[layout::show]] void f(double) = delete;
int main() {}
