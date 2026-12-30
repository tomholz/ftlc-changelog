#include "q.h"
int from_b() { Q<int> q('a', 1); Q<long> p(2.5, 1); R r(1.5f); return q.v + int(p.v) + r.v; }
