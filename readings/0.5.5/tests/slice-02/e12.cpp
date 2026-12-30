#include <string_view>
constexpr std::string_view why() { return "sizes differ here"; }
static_assert(sizeof(int) == 5, why());
int main() {}
