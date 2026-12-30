#include <string>
struct K { std::string v; int len() const { return int(v.size()); } };
int f(const K& k) { return k.len(); }
