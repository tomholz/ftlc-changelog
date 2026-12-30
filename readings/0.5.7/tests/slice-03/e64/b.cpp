#include "h.h"
int helper(int v) { return v + 100; }
int outside(int v) { return helper(v); }
