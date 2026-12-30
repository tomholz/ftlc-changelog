namespace n { struct S; int g(S* p) { return p ? 1 : 0; } }
namespace m { struct S { double d; }; }
int h() { m::S s{2.0}; return int(s.d); }
