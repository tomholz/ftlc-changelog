#include <map>
struct K { int v; K(int x) : v(x) {} K(K&&) = default; K(const K&) = delete; bool operator<(const K& o) const { return v < o.v; } };
int main() { std::map<K, int> m; const K k(1); m[k] = 2; return (int)m.size() - 1; }
