template <class F> int call(F& f) { return f(); }
int main() { return call([] { return 0; }); }
