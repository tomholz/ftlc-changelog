// Conditions on calls of std::string members that have no overload for the argument.
#include <cstdio>
#include <string>
template <class S> concept cmp_int = requires(const S& s) { s.compare(1); };
template <class S> concept find_ip = requires(const S& s, int* p) { s.find(p); };
template <class S> concept resize_p = requires(S& s, const char* p) { s.resize(p); };
int main() {
  std::printf("%d%d%d\n", cmp_int<std::string>, find_ip<std::string>, resize_p<std::string>);
}
