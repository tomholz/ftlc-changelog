#include <cstdio>
template <class T> struct Outer {
    struct It {
        int v;
        It(int k) : v(k) {}
        It(int k, Outer o) : v(k + o.n) {}
        It(Outer o, long) : v(o.n) {}
    };
    int n = 2;
    It it{3};
    It other() { return It(4, *this); }
};
int main() { Outer<int> o; std::printf("%d %d\n", o.it.v, o.other().v); }
