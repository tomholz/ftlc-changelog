template <class T, int N> constexpr int v = 1;
template <class T> struct Show;
template <auto& R> struct Ref;
Ref<v<int, 3>> r;
int main() {}
