extern thread_local int t;
int f() { return ++t; }
thread_local int t = 4;
int g(int n) { return t + n; }
