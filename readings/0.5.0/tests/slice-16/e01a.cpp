#include <cstdio>
#include <string>
#define STR(x) #x
#define XSTR(x) STR(x)
#define TYPE ::std::string
int main() {
    std::puts(STR(::std::string));
    std::puts(XSTR(TYPE));
    std::puts(STR(a = :: std :: string()));
}
