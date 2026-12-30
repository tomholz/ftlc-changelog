#include <cstdio>
#include <string>
enum class E { A = 65 };
int main() { std::string s(3, E::A); std::printf("accepted %zu\n", s.size()); }
