#include <optional>
int main() { std::optional<std::in_place_t> o; return o.has_value(); }
