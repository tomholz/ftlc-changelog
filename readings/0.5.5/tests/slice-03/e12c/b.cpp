struct Size { int n; Size(int k) : n(k * 10) {} };
struct Shape { int w; };
template <class T> int width() { return sizeof(T); }
int other() { return Size(5).n + Shape{6}.w + width<Shape>() + width<Size>(); }
