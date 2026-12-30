#define VALUE 1
#include "h.h"
#undef VALUE
#define VALUE 3
#include "h.h"
int g() { S s{VALUE}; return s.v; }
