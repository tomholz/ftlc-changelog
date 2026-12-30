namespace M { struct T { char c; }; namespace Q { const int k = 2; } }
namespace W { using namespace M; int before() { return sizeof(T) * 10 + Q::k; } }
#include "t.h"
int other() { return W::before() * 100 + sizeof(T); }
int pick(int) { return 0; }
