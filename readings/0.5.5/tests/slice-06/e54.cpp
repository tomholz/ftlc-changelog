// A class template used before its definition, with an explicit specialization given before the primary's body.
#include <cstdio>
template <class T> struct A;
extern A<int>* p; extern A<char>* q;
template <> struct A<int> { int v = 7; };
template <class T> struct A { char v = 'x'; };
A<int> a; A<char> c;
A<int>* p = &a; A<char>* q = &c;
int main() { std::printf("%d %c %d\n", p->v, q->v, (int)sizeof(A<int>)); }
