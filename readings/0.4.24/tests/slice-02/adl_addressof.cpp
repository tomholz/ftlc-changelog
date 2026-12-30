#include <cstdio>
#include <iterator>
#include <list>
#include <optional>
#include <set>
#include <vector>
namespace mine {
struct Item {
    int n;
    Item(int v) : n(v) {}
    bool operator<(const Item& o) const { return n < o.n; }
};
// A name of the program's own that argument-dependent lookup can find.
template <class T> T* addressof(T& t) { return &t; }
}
int main() {
    std::vector<mine::Item> v;
    *std::back_inserter(v) = mine::Item(1);
    std::optional<mine::Item> o(mine::Item(2));
    std::list<mine::Item> l;
    l.push_back(3);
    std::set<mine::Item> s;
    s.insert(mine::Item(4));
    std::printf("%d %d %d %d\n", v[0].n, o->n, l.begin()->n, s.begin()->n);
}
