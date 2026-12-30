#include <cstdio>
#include <string>
enum class E { A };
enum F { G = 65 };
std::string& operator+=(std::string& s, E) { return s.append("<E>"); }
std::string& operator+=(std::string& s, F) { return s.append("<F>"); }
int main() { std::string s; s += E::A; s += G; std::printf("%s\n", s.c_str()); }
