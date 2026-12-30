namespace n { struct S* p; struct S { long x, y; }; } int fb() { n::S s{3, 4}; n::p = &s; return int(n::p->y); }
