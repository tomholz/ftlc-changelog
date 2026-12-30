#include <cstddef>
#include <cstdio>
#include <iterator>
#include <string>
struct It {
    using value_type = std::string;
    using difference_type = std::ptrdiff_t;
    std::string* p;
    std::string& operator*() { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
};
int main() {
    std::string s = "a string that is long enough to be on the heap";
    It i{&s};
    std::string t = std::ranges::iter_move(i);
    std::printf("%d %d\n", int(t.size()), int(s.size()));
}
