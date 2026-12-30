// The error in a function template that is instantiated by taking its address names the place of the use.
template <class T> int f(T t) { return t.none; }
template <class T> int g(T) { int (*p)(T) = &f<T>; return p(1); }
int main() { return g(1); }
