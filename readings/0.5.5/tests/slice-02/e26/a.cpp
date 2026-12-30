template <class T> struct Box { T v; int twice(); };
template <class T> int Box<T>::twice() { return v * 2; }
template struct Box<int>;
