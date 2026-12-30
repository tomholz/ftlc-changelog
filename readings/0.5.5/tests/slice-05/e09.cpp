#include <cstdio>
struct X { struct T { int a = 1; }; };
struct L : virtual X {}; struct R : virtual X {}; 
struct Y { struct T { int a = 2; }; };
struct M : X { struct T { int a = 3; }; };
struct N : virtual X { struct T { int a = 4; }; };
struct P : virtual X { };
struct Q : P, N {};
struct V { struct T { int a = 5; }; };
struct VA : virtual V {}; struct VB : virtual X {};
struct AMB : VA, VB {};
struct Z : virtual V, virtual X { struct T { int a = 6; }; };
struct BOTH : AMB, Z {};
int main() { printf("%d %d\n", Q::T{}.a, BOTH::T{}.a); }
