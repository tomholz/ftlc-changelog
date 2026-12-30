#include <cstdio>
#include <string>
enum class E { A = 65 };
int main() { std::string s; s = E::A; std::printf("accepted %zu\n", s.size()); }
