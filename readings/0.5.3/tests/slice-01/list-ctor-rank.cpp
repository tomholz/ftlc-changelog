#include <cstdio>
#include <initializer_list>
#include <string>
struct N { N(int) {} };
struct S {
    S(std::initializer_list<N>) { std::puts("N"); }
    S(std::initializer_list<int>) { std::puts("int"); }
};
struct Q {
    Q(std::initializer_list<std::string>) { std::puts("string"); }
    Q(std::initializer_list<const char*>) { std::puts("chars"); }
};
int main() { S a{1, 2}; S b{'a', 'b'}; Q q{"x", "y"}; }
