#include <cstdio>
#include <type_traits>
using I = int;
const I static a = 3;
const I inline b = 4;
struct S { const I static c = 5; const I mutable* p; };
int main() { std::printf("%d %d %d %d\n", std::is_const_v<decltype(a)>, std::is_const_v<decltype(b)>, std::is_const_v<decltype(S::c)>, std::is_same_v<decltype(S::p), const int*>); }
