#define EMPTY
#define ID(x) x
#define TWICE(x) x x[x]
#define CNT(x) x,x __COUNTER__ x
#define F(a,b,c) [a](b)#c a+b
#define G(a,...) <a|__VA_ARGS__|a>
#define CAT(a,b) a##b
#define LP (
#define H(x) ID LP x )
#define R(x) R2(x) R
#define R2(x) R(x)
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
const char *t[] = {
XSTR(TWICE(ID(q) EMPTY)), XSTR(CNT(__COUNTER__)), XSTR(F(1 , EMPTY 2,"a\n" x)), XSTR(G(1, 2,3 , 4,,5)),
XSTR(G()), XSTR(CAT(I,D)(z) - EMPTY EMPTY -), XSTR(H(4) H(H(5))), XSTR(R(1)(2)(3)), XSTR(ID(ID)(ID)(7)),
XSTR(ID( EMPTY ) EMPTY-ID()+), XSTR(CAT(,x)CAT(y,)CAT(,)), STR("a\t\1\\" , 'c' "\x7f"L"w" u8"z"  .5e+3 1ull),
XSTR(ID(-EMPTY-)ID(-)-), XSTR(TWICE(TWICE(ID))(1)), XSTR(G(ID EMPTY,(3) , ID )(4))
};
#include <stdio.h>
int main(void) { for (unsigned i = 0; i < sizeof t / sizeof *t; ++i) puts(t[i]); }
