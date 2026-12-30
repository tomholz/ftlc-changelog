#include <memory>
struct D { void operator()(int* p) const { delete[] p; } };
int f(const std::unique_ptr<int[], D>& p) { return *p; }
int main() {}
