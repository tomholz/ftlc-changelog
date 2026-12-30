enum class E { A, B };
template <class T> int f(T) { E e = 1; return int(e); }
int main() { return f(0) - 1; }
