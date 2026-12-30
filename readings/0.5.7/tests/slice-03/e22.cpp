#include <variant>
int main() { std::variant<int, int> v(std::in_place_index<1>, 4); return std::get<int>(v); }
