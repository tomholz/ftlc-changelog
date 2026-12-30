#include <x86intrin.h>
void w(int* p) { _m_prefetchw(p); }
