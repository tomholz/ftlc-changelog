#include <cstdio>
#include <initializer_list>
#include <type_traits>
int main() { const int a = 1; const char* const s = "x"; auto l = {a, 2}; auto m = {s}; printf("%d %d\n", std::is_same_v<decltype(l), std::initializer_list<int>>, std::is_same_v<decltype(m), std::initializer_list<const char*>>); }
