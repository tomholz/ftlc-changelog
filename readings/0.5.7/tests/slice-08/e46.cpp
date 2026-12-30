#include <variant>
int main() { return sizeof(std::variant<>) == 0; }
