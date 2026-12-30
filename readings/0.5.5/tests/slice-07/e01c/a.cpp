template <class T> int pick(T*) { return 1; }
int from_a() { int x = 0; return pick(&x); }
