struct A { int n; A(int n) : n(n) {} void set() { n = 1; } };
template <class T> const A a{sizeof(T)};
int main() { a<int>.set(); }
