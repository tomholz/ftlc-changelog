#include <cstdio>
struct O {
    static int hidden() { return 9; }
    typedef struct In { int f() { return hidden(); } O* o; } In_t;
    typedef struct { int f() { return 3; } } Anon_t;
private:
    static int priv() { return 8; }
    typedef struct In2 { int f() { return priv(); } } In2_t;
public:
    static int g() { In2_t t; return t.f(); }
};
int main() { O::In_t t; O::Anon_t a; O::In u; printf("%d %d %d %d\n", t.f(), a.f(), u.f(), O::g()); }
