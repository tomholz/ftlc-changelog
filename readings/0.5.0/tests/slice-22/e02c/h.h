#pragma once
#define COUNTER(n) static int n = 0
COUNTER(counter);
static int bump() { return ++counter; }
