#include <cstdio>
#include <forward_list>
#include <functional>
#include <future>
#include <mutex>
#include <unordered_set>
namespace mine {
struct Mutex { void lock() {} void unlock() {} bool try_lock() { return true; } };
struct Item { int n; bool operator==(const Item&) const = default; };
struct Hash { unsigned long operator()(const Item& i) const { return (unsigned long)i.n; } };
template <class T> T* addressof(T& t) { return &t; }
Item global{4};
}
int main() {
    mine::Mutex a, b;
    { std::unique_lock<mine::Mutex> l(a); std::printf("%d", int(l.owns_lock())); }
    std::lock(a, b);
    std::forward_list<mine::Item> f;
    f.push_front({2});
    std::unordered_set<mine::Item, mine::Hash> u;
    u.insert(mine::Item{3});
    auto r = std::async(std::launch::deferred, []() -> mine::Item& { return mine::global; });
    std::printf(" %d %d %d\n", f.begin()->n, u.begin()->n, r.get().n);
}
