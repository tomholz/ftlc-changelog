#include <cstdio>
#include <string>
struct Agg { int a; };
struct NoConstexpr { NoConstexpr(); int a; };
struct Con { constexpr Con(int x) : a(x) {} int a; };
struct Dtor { ~Dtor(); };
int main() {
    std::printf("%d%d%d%d%d%d\n", int(__is_literal_type(int)), int(__is_literal_type(Agg)), int(__is_literal_type(NoConstexpr)),
                int(__is_literal_type(Con)), int(__is_literal_type(Dtor)), int(__is_literal_type(int&)));
}
