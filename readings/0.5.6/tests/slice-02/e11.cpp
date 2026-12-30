#include <string>
template <class T> void f(const T& s) { s.clear(); }
int main() { std::string s = "a"; f(s); return 0; }
