#include <cstdio>
#include <string>
struct Text : std::string {
  using std::string::append;
  Text& append(const char*) { std::printf("own "); return *this; }
};
int main() {
  Text t;
  t.append("x");
  t.append(2, 'y');
  std::printf("%s\n", t.c_str());
}
