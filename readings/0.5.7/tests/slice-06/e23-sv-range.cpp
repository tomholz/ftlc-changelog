#include <cstdio>
#include <string_view>
struct End { const char* e; };
struct R {
  const char* p; unsigned n;
  const char* begin() const { return p; }
  End end() const { return End{p + n}; }
  unsigned size() const { return n; }
};
bool operator==(const char* a, End b) { return a == b.e; }
int main() {
  R r{"hello", 4};
  std::string_view s(r);
  std::printf("%.*s\n", (int)s.size(), s.data());
}
