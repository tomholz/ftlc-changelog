// a null test of the address of a reference parameter, reached through a pointer
extern void a(), b();
static inline bool there(const int* p) { return p != nullptr; }
void f(const int& r) { if (there(&r)) a(); else b(); }
