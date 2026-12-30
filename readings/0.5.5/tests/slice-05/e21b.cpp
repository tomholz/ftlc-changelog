struct A { int n = 3; template <class T> A(T) {} };
int main() { A a; return a.n; }
