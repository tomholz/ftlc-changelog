#include <unordered_map>
struct K { int v; K(int x) : v(x) {} K(const K&) = delete; bool operator==(const K& o) const { return v == o.v; } };
struct H { std::size_t operator()(const K& k) const { return k.v; } };
int main() { std::unordered_map<K, int, H> m; m[K(1)] = 2; return (int)m.size() - 1; }
