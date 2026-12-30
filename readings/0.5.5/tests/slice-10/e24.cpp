#include <cstdint>
#include <random>
static_assert(std::is_same_v<decltype(std::ranlux24_base::default_seed), const std::uint_least32_t>);
static_assert(std::is_same_v<decltype(std::ranlux48_base::default_seed), const std::uint_least32_t>);
int main() {}
