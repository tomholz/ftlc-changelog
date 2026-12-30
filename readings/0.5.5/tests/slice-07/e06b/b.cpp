template <class T> int f() { return int(sizeof(T)); }
template int f<int>();
template <int N> int f() { return N; }
template int f<3>();
