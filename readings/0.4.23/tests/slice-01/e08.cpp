#include <cstdio>
struct Name {
  const char* p;
  Name(const char* s) : p(s) {}
  ~Name() { p = nullptr; }
};
struct Item {
  char first;
  int n;
  Item(const Name& a, int b) : first(a.p[0]), n(b) {}
};
int two() { return 2; }
template <class T> Item table[2] = {Item(Name("abc"), sizeof(T)), Item(Name("xyz"), two())};
int main() {
  std::printf("%c%d %c%d\n", table<int>[0].first, table<int>[0].n, table<int>[1].first, table<int>[1].n);
}
