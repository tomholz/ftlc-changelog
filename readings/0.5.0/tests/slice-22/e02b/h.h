#pragma once
#include "m.h"
MAKE_COUNTER(counter)
static int bump() { return ++counter; }
