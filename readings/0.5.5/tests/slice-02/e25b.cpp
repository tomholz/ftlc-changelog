#include <cstdio>
#include <tuple>
#include <variant>
#include <map>
#include <memory>
#include <functional>
struct Node;
using Tup = std::tuple<Node, int>;
using Var = std::variant<Node, int>;
typedef std::map<int, std::pair<Node, int>> Map;
struct K { int v; };
using Less = std::less<K>;
using KMap = std::map<K, int>;
template <> struct std::less<K> { bool operator()(const K& a, const K& b) const { return a.v > b.v; } };
struct Node { int v; };
int main() { Tup t{Node{1}, 2}; Var v = Node{3}; Map m; m.insert({4, {Node{5}, 6}}); KMap k{{K{1}, 1}, {K{2}, 2}}; printf("%d %d %d %d %d\n", std::get<0>(t).v, std::get<0>(v).v, m.at(4).first.v, k.begin()->second, Less()(K{2}, K{1})); }
