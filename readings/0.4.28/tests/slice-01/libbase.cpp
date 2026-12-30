#include <cstdio>
#include <string>
struct Tag { long t = 5; };
struct D : Tag, std::string { D() : std::string("text") {} };
int main() {
  D d;
  D* p = &d;
  std::string* s = p;
  std::string* c = (std::string*)p;
  D* back = static_cast<D*>(s);
  D& ref = static_cast<D&>(*s);
  std::printf("%s %s %d %d %d %ld\n", s->c_str(), c->c_str(), back == p, &ref == p, s == p, back->t);
}
