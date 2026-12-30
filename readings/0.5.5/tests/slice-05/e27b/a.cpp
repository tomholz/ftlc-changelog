#include <typeinfo>
namespace { struct A {}; }
const std::type_info& a() { return typeid(A); }
