// Library templates over a nested class of a class template whose definition stands outside, further down.
#include <cstdio>
#include <functional>
#include <list>
#include <memory>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>
template <class T> struct Tree {
    struct Node;
    using List = std::list<Node>;
    using Vec = std::vector<Node>;
    using Two = std::pair<Vec, std::shared_ptr<Node>>;
    typename List::iterator at;
    typename Vec::const_iterator cat;
    static_assert(std::is_same_v<typename Vec::value_type, Node>);
    std::function<int(const Node&)> fn;
    Two two;
    List list;
    std::tuple<> none;
    Node make(T v);
};
template <class T> struct Tree<T>::Node { T v; Vec more; };
template <class T> typename Tree<T>::Node Tree<T>::make(T v) { return Node{v, {}}; }
int main() {
    Tree<int> t;
    t.list.push_back(t.make(4));
    t.at = t.list.begin();
    t.two.first.push_back(t.make(5));
    t.cat = t.two.first.begin();
    t.fn = [](const Tree<int>::Node& n) { return n.v; };
    std::printf("%d %d %d\n", t.at->v, t.cat->v, t.fn(*t.at));
}
