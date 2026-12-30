#include <cstdio>
#include <string>
struct Name : std::string { using std::string::string; };
int main() {
  std::string s = "abcabc";
  Name n("ca");
  printf("%d %d\n", (int)s.find(n), (int)s.rfind(n));
}
