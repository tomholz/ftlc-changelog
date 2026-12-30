#include <cstdio>
#include <deque>
#include <list>
#include <string>
#include <unordered_set>
struct It { int i; using difference_type = long; using value_type = int; int operator*() const { return i; } It& operator++() { ++i; return *this; } void operator++(int) { ++i; } bool operator==(int e) const { return i == e; } };
struct Rg { It begin() const { return {1}; } int end() const { return 4; } };
int main() {
    std::deque<int> d(std::from_range, Rg{}); std::list<int> l(std::from_range, Rg{}); std::unordered_set<int> u(std::from_range, Rg{});
    std::string s(std::from_range, "ab");
    std::printf("%zu %zu %zu %zu\n", d.size(), l.size(), u.size(), s.size());
}
