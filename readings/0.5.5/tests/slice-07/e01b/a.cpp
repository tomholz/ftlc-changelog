#include "x.h"
namespace N { template <class T> int show(T) { return 1; } }
int from_a() { return show(N::X()); }
