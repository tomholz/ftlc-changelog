// The message of "= delete("reason")" for functions, special members and member template specialisations.
struct S { S() = default; S(const S&) = delete("S is unique"); template <class T> void f(T) {} };
template <> void S::f(int) = delete("no ints");
void g(int) = delete("g takes no int");
int main() {
#if defined(ONE)
    S s; s.f(1);
#elif defined(TWO)
    S s; S t = s;
#else
    g(1);
#endif
}
