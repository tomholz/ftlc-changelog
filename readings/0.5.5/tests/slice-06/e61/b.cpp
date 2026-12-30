namespace { template <class T> struct Box { T v[2]; }; }
int b() { return sizeof(Box<int>); }
