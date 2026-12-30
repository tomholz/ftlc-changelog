// Temporaries in the initializer of a std::string base and of a member are destroyed at the end of each.
#include <cstdio>
#include <string>
struct L { const char* n; L(const char* s) : n(s) { std::printf("+%s ", n); } ~L() { std::printf("-%s ", n); } };
const char* text(const L& l) { return l.n; }
int len(const L& l) { return l.n[0]; }
struct X : std::string {
    int m;
    X() : std::string(text(L("base"))), m(len(L("member"))) { std::printf("body "); }
};
int main() { X x; std::printf("%s\n", x.c_str()); }
