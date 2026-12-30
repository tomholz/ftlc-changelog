#include "h.h"
Base* make() { return new Outer<int>::Inner; }
