#include <cstdio>
#include <memory>
#include <vector>
template <class T> struct Cell { std::unique_ptr<T> p; std::vector<T> v; Cell() = default; Cell(Cell&&) = default; };
template <class T> struct Tree { std::vector<Cell<T>> kids; ~Tree() {} int add() { kids.emplace_back(); kids.push_back(Cell<T>{}); return int(kids.size()); } };
struct Rec { const std::vector<Rec> kids; const std::vector<std::vector<int>> w; };
struct C { const std::vector<std::vector<int>> a; C(const std::vector<std::vector<int>>& x) : a(x) {} };
int main() {
    Tree<int> t; Tree<Tree<int>*> u;
    Rec r{{Rec{}, Rec{}}, {{1}, {2, 3}}};
    C c({{1}, {2, 3}, {4}});
    static const std::vector<std::vector<int>> s{{1}, {2}};
    std::printf("%d %d %zu %zu %zu %zu\n", t.add(), u.add(), r.kids.size(), r.w[1].size(), c.a.size(), s.size());
}
