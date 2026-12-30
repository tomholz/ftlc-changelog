#include <cstdio>
#define S(...) S_(__VA_ARGS__)
#define S_(...) #__VA_ARGS__
#define P(x, ...) puts(#x " = [" S(x) "]")
#define N0 zero
#define EMPTY
#define A1(X, ...) #__VA_OPT__(X##X X##X)
#define A2(X, ...) __VA_OPT__(a X ## X) ## b
#define A3(X, ...) __VA_OPT__(X) ## 1
#define A4(X, ...) p ## __VA_OPT__(X q)
#define A5(X, ...) #__VA_OPT__(X) ## _s
#define A6(X, ...) [__VA_OPT__(X) X]
#define A7(X, ...) f(X __VA_OPT__(,) ## __VA_ARGS__)
#define A8(X, ...) __VA_OPT__(X ## __VA_ARGS__) + #__VA_OPT__( X  , __VA_ARGS__ )
#define A9(X, ...) p ## __VA_OPT__() ## q ## __VA_OPT__(X)
#define A10(...) __VA_OPT__(a) ## __VA_OPT__(b)
int main() {
    puts(A1(, 1)); puts(A1(z, 1)); puts(A1(z));
    P(A2(, 1)); P(A2(c, 1)); P(A2(c));
    P(A3(N0, 1)); P(A3(N0));
    P(A4(N0, 1)); P(A4(N0)); P(A4(EMPTY, 1));
    P(A6(N0, 1)); P(A6(EMPTY, 1)); P(A6(N0, EMPTY));
    P(A7(N0, N0)); P(A7(N0));
    P(A8(N0, N0)); P(A8(N0));
    P(A9(N0, 1)); P(A9(N0));
    P(A10(1)); P(A10());
}
