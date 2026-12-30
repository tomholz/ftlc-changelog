namespace one { struct Item; int read(Item*); }
namespace two { struct Item { double d; char c; }; }
int other(one::Item* p) { two::Item i{2.0, 3}; return i.c + one::read(p); }
namespace one { struct Item { int v; }; int read(Item* p) { return p->v; } }
