#include <cstdio>
#include <string>
struct K { ::std::string v; int len() const { return int(v.size()); } };
int f(const K& k);
int main() { std::printf("%d\n", f(K{"abc"})); }
