#include <cstdio>
#include <vector>
struct Bits : std::vector<bool> {
  void invert() { flip(); }
};
int main() {
  Bits b;
  b.push_back(false);
  b.invert();
  std::printf("%d\n", (int)b[0]);
}
