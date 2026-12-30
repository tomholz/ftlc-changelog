#include <expected>
#include <type_traits>
std::expected<const int, int> e = 1;
static_assert(std::is_same_v<decltype(e.transform_error([](int) { return 2L; })), std::expected<const int, long>>);
int main() {}
