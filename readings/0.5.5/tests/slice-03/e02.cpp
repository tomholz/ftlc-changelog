#include <cstdio>
struct S {
    operator int() const { return 1; }
    operator char() const { return 'c'; }
};
int main() {
    S s;
    switch (s) {
    case 1: std::puts("int"); break;
    default: std::puts("other");
    }
}
