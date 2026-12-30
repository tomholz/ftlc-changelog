#include <charconv>
#include <cstdio>
int main() {
  unsigned __int128 v = 1;
  unsigned long long h = 14695981039346656037ull;
  for (int i = 0; i < 20000; i++) {
    char b[50];
    auto r = std::to_chars(b, b + 50, i & 1 ? (__int128)v : -(__int128)(v >> 1));
    for (char* p = b; p != r.ptr; p++) h = (h ^ (unsigned char)*p) * 1099511628211ull;
    v = v * 7 + i;
    if (i % 50 == 0) v = (unsigned __int128)10000000000000000000ull * (i + 1);
  }
  char b[50];
  *std::to_chars(b, b + 50, ~(unsigned __int128)0).ptr = 0;
  std::printf("%llx %s\n", h, b);
}
