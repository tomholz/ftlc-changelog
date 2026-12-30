#include <cstdio>
#include <typeinfo>
namespace { struct A {}; }
const std::type_info& a();
int main() { puts(typeid(A).name()); puts(a().name()); printf("%d\n", typeid(A) == a()); }
