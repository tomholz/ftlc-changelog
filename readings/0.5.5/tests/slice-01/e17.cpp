#include <cstdio>
struct Outer {
    struct Name { int x; };
    struct Inner {
        int Name = 5;
        int get() { return (Name) + 1; }
        int twice() { Name * 2; return Name * 2; }
    };
};
int main() { Outer::Inner i; std::printf("%d %d\n", i.get(), i.twice()); }
