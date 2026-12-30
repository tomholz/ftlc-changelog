#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
static unsigned long x = 88172645463325252UL;
static unsigned long rnd() { x ^= x << 13; x ^= x >> 7; x ^= x << 17; return x; }
static unsigned long h = 1469598103934665603UL, he = 7;
static void one(const std::string& s) {
  errno = 0;
  char* end;
  long double v = strtold(s.c_str(), &end);
  unsigned char b[16] = {};
  memcpy(b, &v, 10);
  for (int i = 0; i < 10; i++) h = (h ^ b[i]) * 1099511628211UL;
  h = (h ^ (unsigned long)(end - s.c_str())) * 1099511628211UL;
  he = he * 31 + (errno == ERANGE);
}
static std::string digits(int n) {
  std::string s(1, (char)('1' + rnd() % 9));
  while ((int)s.size() < n) s += (char)('0' + rnd() % 10);
  return s;
}
static void show(const char* n) { printf("%s %016lx errno %016lx\n", n, h, he); }
int main() {
  for (int i = 0; i < 5000; i++) { std::string d = digits(1 + rnd() % 19); one(d + "e" + std::to_string((int)(rnd() % 9800) - 4950)); }
  show("up to 19 digits");
  for (int i = 0; i < 3000; i++) { std::string d = digits(20 + rnd() % 40); one(d + "e" + std::to_string((int)(rnd() % 9700) - 4990)); }
  show("20 to 59 digits");
  for (int i = 0; i < 300; i++) { std::string d = digits(700 + rnd() % 900); one(d + "e" + std::to_string((int)(rnd() % 5000) - 4900)); }
  show("long");
  for (int i = 0; i < 500; i++) { std::string d = digits(1 + rnd() % 25); one(d + "e-" + std::to_string(4930 + rnd() % 40)); }
  show("near the smallest");
  one("0x1p-16446"); one("18446744073709551617.5"); one("36893488147419103233"); one("0." + std::string(3000, '0') + "123");
  one("1" + std::string(4000, '0')); one("1.18973149535723176506e4932"); one("1.189731495357231765085759326628007e4932");
  show("single cases");
}
