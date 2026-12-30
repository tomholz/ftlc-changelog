#include <cstdio>
#include <string>
struct Q : std::string {
  using std::string::string;
  using std::string::operator[];
  int operator[](double) { return 8; }
};
int main() {
  Q q("abc");
  std::size_t i = 1;
  printf("%d %d\n", (int)q[i], (int)q[1.5]);
}
