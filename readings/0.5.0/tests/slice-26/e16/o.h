#include <cstdio>
struct Obj {
    const char* n;
    Obj(const char* s) : n(s) { std::printf("make %s\n", n); }
    ~Obj() { std::printf("drop %s\n", n); }
};
static Obj obj(NAME);
