template <class T> struct X { static_assert(sizeof(T) == 4 five); int v; };
int main() { X<int> x{1}; return x.v - 1; }
