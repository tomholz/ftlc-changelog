#include <algorithm>
#include <cstdio>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <type_traits>
#include <vector>
template <class T> concept forward = sizeof(T) > 1;
template <class T> concept get = sizeof(T) > 1;
template <class T> concept is_same_v = sizeof(T) > 1;
template <class T> concept move = sizeof(T) > 1;
template <class T> concept pair = sizeof(T) > 1;
template <class T> concept allocator = sizeof(T) > 1;
template <class T> concept less = sizeof(T) > 1;
int main() {
    std::map<std::string, int> m{{"a", 1}, {"b", 2}};
    std::vector<int> v{3, 1, 2};
    std::sort(v.begin(), v.end(), std::less<int>());
    auto t = std::make_tuple(1, std::string("x"));
    auto p = std::make_unique<std::string>("abc");
    std::function<int(int)> f = [](int x) { return x + 1; };
    std::printf("%d %d %d %d %d %d\n", m["b"], v[0], int(pair<int>), std::get<0>(t), int(p->size()), f(1));
}
