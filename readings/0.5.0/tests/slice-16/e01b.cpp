#include <cstdio>
namespace std { struct slice16_thing { int v[4]; }; }
namespace user {
namespace std { struct slice16_thing { char c; }; }
int size_of_global = sizeof(::std::slice16_thing);
int size_of_nested = sizeof(std::slice16_thing);
}
int main() { std::printf("%d %d\n", user::size_of_global, user::size_of_nested); }
