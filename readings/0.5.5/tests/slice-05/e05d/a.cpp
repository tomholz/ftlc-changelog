void f(long);
void f(int) = delete("use g instead");
struct A { A(const A&) = delete("A is unique"); A() {} void m() = delete("m is gone"); friend void fr(A&, int) = delete("no friend call"); };
template <class T> struct T1 { void h(); };
template <> void T1<int>::h() = delete("not for int");
void fr(A&, int);
int main() {
#if CASE == 1
    f(1);
#elif CASE == 2
    A a; A b(a);
#elif CASE == 3
    A a; a.m();
#elif CASE == 4
    A a; fr(a, 1);
#elif CASE == 5
    T1<int> t; t.h();
#elif CASE == 6
    void (*p)(int) = f;
#endif
}
