#include <cstdio>
struct S { int v = 3; };
int main() {
    const S* p = new const struct S;
    std::printf("%d\n", p->v);
    delete p;
}
