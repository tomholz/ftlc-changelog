template <class T> int next(T) { static int n = 0; return ++n; }
int other() { return next(1); }
