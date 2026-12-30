// A program's iterator_traits for its own iterator class template, used by the library.
#include <algorithm>
#include <cstdio>
#include <iterator>
template <class T> struct It {
    T* p;
    T& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It o = *this; ++p; return o; }
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
};
template <class T> struct std::iterator_traits<It<T>> {
    using value_type = T; using difference_type = long; using pointer = T*; using reference = T&;
    using iterator_category = std::forward_iterator_tag;
};
int main() {
    int v[] = {3, 1, 2};
    It<int> b{v}, e{v + 3};
    std::printf("%d %d %d\n", int(std::distance(b, e)), *std::max_element(b, e), int(std::count(b, e, 1)));
}
