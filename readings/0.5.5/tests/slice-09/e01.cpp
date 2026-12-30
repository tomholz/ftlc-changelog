#include <cxxabi.h>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <typeinfo>
#include <vector>
namespace app { template <class T, int N> struct Box {}; }
static void show(const char* m) {
  int status = 99;
  char* s = abi::__cxa_demangle(m, nullptr, nullptr, &status);
  std::printf("%d %s\n", status, s ? s : "(null)");
  std::free(s);
}
int main() {
  show("_Z3addii");
  show("_ZN3app6WidgetC1ERKSs");
  show("_ZNKSt6vectorIiSaIiEE4sizeEv");
  show("_Z5applyPFidERA4_c");
  show(typeid(app::Box<const char*, 3>).name());
  show(typeid(std::map<int, std::vector<long>>).name());
  show("not a name");
}
