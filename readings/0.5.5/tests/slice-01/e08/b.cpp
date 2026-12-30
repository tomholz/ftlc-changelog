namespace n { struct Shared { char c[9]; }; }
using namespace n;
int early() { return sizeof(Shared); }
#include "h.hpp"
int late() { return ::early(); }
