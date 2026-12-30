#include <cstdio>
inline int where(const char* f = "") { const char* n = __FILE__; return n[0] ? 1 : 0; }
int other() { return where(); }
