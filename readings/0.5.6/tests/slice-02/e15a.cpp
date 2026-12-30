#include <string>
enum class E { e = 65 };
int main() { std::string s; s.push_back(E::e); s.clear(1); return int(s.size(2)); }
