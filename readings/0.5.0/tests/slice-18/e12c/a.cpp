#include <new>
struct Big { int n; char room[4000]; Big() : n(1) {} };
Big* many(long k) { return new (std::nothrow) Big[k]; }
