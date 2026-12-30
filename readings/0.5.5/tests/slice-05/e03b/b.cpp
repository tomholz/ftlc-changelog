#include <cstdio>
#include <cstring>
#include <string>
extern "C" int get(char*, size_t);
int main() { char b[64] = "", c[64]; int r = get(b, sizeof b); std::string s = strerror_r(2, c, sizeof c); printf("%d %s %s\n", r, b, s.c_str()); }
