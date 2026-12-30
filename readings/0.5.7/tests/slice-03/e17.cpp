#include <memory>
struct S { std::unique_ptr<int> p; ~S() {} };
int main() { S a; S b = std::move(a); return b.p != nullptr; }
