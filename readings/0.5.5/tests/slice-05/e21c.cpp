#include <cstdio>
struct A { int n = 3; template <class T> A(T) {} };
template <class T> concept DefParen = requires { T(); };
template <class T> concept DefBrace = requires { T{}; };
template <class T> concept DefNew = requires { new T; };
int main() { printf("%d %d %d\n", DefParen<A>, DefBrace<A>, DefNew<A>); }
