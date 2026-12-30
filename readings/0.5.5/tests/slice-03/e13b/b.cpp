namespace { template <class T, int N> struct Box { T v[N]; }; }
struct Pair { int a = 4; };
template <class T> int get(T t) { Pair p; return p.a + t.v[1]; }
int other() { Box<int, 2> b{{5, 6}}; return get(b); }
