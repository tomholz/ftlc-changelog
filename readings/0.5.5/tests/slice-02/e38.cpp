#include <cstdio>
#include <functional>
#include <type_traits>
using F = std::function<int(char)>;
int main() { using M = decltype(&F::operator()); printf("%d %d\n", std::is_same_v<M, int (F::*)(char) const>, std::is_member_function_pointer_v<M>); }
