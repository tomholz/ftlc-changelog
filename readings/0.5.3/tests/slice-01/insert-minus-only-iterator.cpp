#include <cstdio>
#include <iterator>
#include <vector>
struct It {
    using iterator_category = std::forward_iterator_tag; using value_type = int; using difference_type = long; using pointer = const int*; using reference = const int&;
    const int* p = nullptr;
    const int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
    bool operator==(const It&) const = default;
    long operator-(const It& o) const { return p - o.p; }
};
int main() {
    int a[] = {1, 2, 3}; std::vector<int> v{7, 8};
    v.insert(v.begin() + 1, It{a}, It{a + 3});
    v.insert(v.end(), It{a}, It{a + 1});
    for (int x : v) std::printf("%d ", x);
    std::puts("");
}
