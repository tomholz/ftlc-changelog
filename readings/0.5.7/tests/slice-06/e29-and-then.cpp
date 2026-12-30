#include <optional>
int main() { std::optional<int> o(1); return o.and_then([](int x) { return x - 1; }); }
