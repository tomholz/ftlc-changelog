struct H { template <class T> static int size(T); };
template <class T> int H::size(T) { return sizeof(T); }
template int H::size<double>(double);
template <class T> struct Box { T v; int twice(); };
template <class T> int Box<T>::twice() { return v * 2; }
template struct Box<int>;
