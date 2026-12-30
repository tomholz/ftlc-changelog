#include <cstdio>
#include <cstring>
extern "C" long atol(const char* s) noexcept { return 1000 + (long)std::strlen(s); }
extern "C" char* getenv(const char* n) noexcept { static char b[4] = "own"; return b; }
int main() { std::printf("%ld %s\n", atol("12"), getenv("NOPE")); }
