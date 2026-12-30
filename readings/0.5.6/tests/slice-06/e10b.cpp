#include <vector>
template <class T> struct Never { static_assert(sizeof(T) == 0, "instantiated"); };
typedef Never<int> N;
int main() { std::vector<N*> v; return int(v.size()); }
