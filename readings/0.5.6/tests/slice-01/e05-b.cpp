template <class T> int only_int(T) requires(sizeof(T) == 4) { return 1; }
static_assert(only_int('a') == 1);
int main() {}
