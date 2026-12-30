#include <cstdio>
#include <string>
struct B { std::string s = "ref"; operator std::string&() { return s; } };
struct D : B {};
template <class T> struct TB { operator std::string() const { return "tmpl"; } };
struct TD : TB<int> {};
void set(std::string& s) { s += "!"; }
int f(const std::string& s) { return std::printf("%s\n", s.c_str()); }
int f(int) { return 0; }
int main() { D d; set(d); f(d); f(TD{}); }
