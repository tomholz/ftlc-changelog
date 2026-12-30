template <int N> int get(int x) { return x + N; }
template <class T> int get(int x) { return x + (int)sizeof(T); }
template int get<5>(int);
template int get<double>(int);
