#include <cstdio>
#include <string>
#include <vector>
struct Tag { long t = 5; };
struct D : Tag, std::string { D() : std::string("text") {} };
struct V : Tag, std::vector<int> { V() { push_back(7); } };
int main() {
  D d; V v;
  D* p = &d; V* q = &v;
  std::string* c = (std::string*)p;
  std::vector<int>* w = static_cast<std::vector<int>*>(q);
  std::printf("%s %d %d %d\n", c->c_str(), (*w)[0], (char*)c - (char*)p > 0, (char*)w - (char*)q > 0);
}
