#include <cstdio>
#include <string>
struct D { const char* n; ~D() { std::printf("~%s\n", n); } };
template <class T> auto run(T x) {
  D in{"in"};
  if (x > 1) return 7;
  if (x > 0) throw 5;
  for (T i = 0; i < 2; ++i) { D loop{"loop"}; if (i == 0) continue; break; }
  return 0;
}
int main() {
  D outer{"outer"};
  std::string s = "abc";
  {
    D block{"block"};
    std::printf("%d\n", run(2));
  }
  try { D t{"try"}; run(1L); } catch (int e) { std::printf("caught %d\n", e); }
  std::printf("%d\n", run(short(0)));
  std::printf("%s\n", s.c_str());
}
