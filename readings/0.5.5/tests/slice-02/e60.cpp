#include <string>
template <class T> int f(T t) { std::string s = t; return s.size(); }
int main() { return f(5); }
