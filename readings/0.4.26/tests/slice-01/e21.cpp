#include <cstdio>
struct Base { enum class Kind : int; };
struct Der : Base { };
enum class Der::Kind : int { K1 = 4, K2 };
int main() { std::puts("ok"); }
