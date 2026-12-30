struct B { int w; };
static B b{12};
extern "C" B* get_it() { return &b; }
