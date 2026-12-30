struct W { int v; template <class T> W(T t) : v(int(t) + 1) {} };
int from_b() { W w(2.5); return w.v; }
