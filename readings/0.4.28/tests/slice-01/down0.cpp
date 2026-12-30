#include <cstdio>
#include <string>
struct D : std::string { D() : std::string("text") {} long t = 5; };
int main() {
  D d;
  std::string* s = &d;
  D* back = static_cast<D*>(s);
  D& ref = static_cast<D&>(*s);
  std::printf("%ld %ld\n", back->t, ref.t);
}
