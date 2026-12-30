#include "h.h"
struct Der : Base { Mem m; int f() override { return 2; } };
Base* make() { return new Der; }
struct Never : Base { Mem m; };
int probe(Never* n) { return n->f(); }
