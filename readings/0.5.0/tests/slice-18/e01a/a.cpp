#include <cstdio>
struct Point { int x; int y; int sum() const { return x + y; } };
int weigh(const Point& p);
int main() { Point p{3, 4}; std::printf("%d\n", weigh(p)); }
