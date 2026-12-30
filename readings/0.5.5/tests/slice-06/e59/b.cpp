#include "t.h"
struct Loc {};
namespace z {
inline int pick(...) { return 5; }
template <class T> int test(const T& t) { return pick(t); }
}
int other() { auto l = [] {}; return z::test(Loc{}) * 10 + z::test(l); }
