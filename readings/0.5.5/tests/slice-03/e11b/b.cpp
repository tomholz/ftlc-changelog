namespace N { struct Item { char c; }; int value() { return 2; } const int limit = 20; }
namespace U {
using namespace N;
int f() { return sizeof(Item) + value() + limit; }
}
int other() { return U::f(); }
#include "h.h"
int late() { return value() + limit + sizeof(Item); }
