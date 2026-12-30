#include <cstdio>
#include <vector>
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
#define TYPE ::std::vector<int>
int main() {
    std::puts(STR(::std::vector<int>));
    std::puts(STR(f(:: std::size_t{1})));
    std::puts(XSTR(TYPE));
}
