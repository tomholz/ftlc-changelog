#include "n.h"
int fc(void) { struct I i = {3}; struct N n; n.i = i; return n.i.v; }
