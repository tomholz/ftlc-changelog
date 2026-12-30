#include <cstdio>
#include <string>
struct Any { template <class T> Any(const T&) {} };
struct Tag { int n; };
struct Wrap { Tag t; Wrap(Tag x) : t(x) {} };
std::string& operator+=(std::string& s, const Wrap& w) { s += std::to_string(w.t.n); return s; }
int main() { std::string s = "a"; s += Tag{42}; std::puts(s.c_str()); }
