struct R { int v; };
R pick(int, int = 0) { return {2}; }
namespace lib { int go() { return pick(0).v; } }
int b() { return lib::go(); }
