struct K { int v; const char* file() const { return __FILE__; } };
template <class T> const char* where(T) { return __FILE__; }
