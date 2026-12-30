#include <cstdio>
struct S {
    static thread_local struct In { int v = 3; } a;
    thread_local static struct In2 { int v = 4; } b;
    thread_local static enum class E { x, y } c;
};
thread_local S::In S::a;
thread_local S::In2 S::b;
thread_local S::E S::c = S::E::y;
int main() { S::In i; S::In2 j; printf("%d %d %d %d\n", S::a.v + i.v, S::b.v, j.v, (int)S::c); }
