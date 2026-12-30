#include <cstdio>
extern int log_;
struct D { ~D() { ++log_; } };
struct S { int f(int); };
