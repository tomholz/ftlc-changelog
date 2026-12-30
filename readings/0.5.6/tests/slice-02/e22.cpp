#include <string>
#include <cstdio>
struct U { int k = 1; std::string __base = "abc"; };
template <class T> concept HasSize = requires(T t) { t.size(); };
int main() { U u; std::printf("%d %d\n", int(HasSize<U>), int(u.__base.size())); }
