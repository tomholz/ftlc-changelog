#include <cstddef>
#include <cstdio>
#include <iterator>
#include <string>
#include <type_traits>
struct It {
    using value_type = std::string;
    using difference_type = std::ptrdiff_t;
    std::string* p;
    std::string& operator*() { return *p; }
};
struct ByValue {
    using value_type = int;
    using difference_type = std::ptrdiff_t;
    int operator*() { return 3; }
};
int main() {
    std::printf("%d %d\n", int(std::is_same_v<std::iter_rvalue_reference_t<It>, std::string&&>),
                int(std::is_same_v<std::iter_rvalue_reference_t<ByValue>, int>));
}
