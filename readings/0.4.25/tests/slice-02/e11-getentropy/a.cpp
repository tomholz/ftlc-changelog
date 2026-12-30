#include <cstdio>
#include <cerrno>
#include <unistd.h>
int main() { char b[77]; int r = getentropy(b, 77); std::printf("%d %d\n", r, r ? errno == EINTR : 0); }
