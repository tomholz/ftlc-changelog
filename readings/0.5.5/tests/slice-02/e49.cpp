#include <vector>
struct A { int size() { return 1; } int front = 2; };
struct D : std::vector<int>, A {};
int main() { D d; return d.front; }
