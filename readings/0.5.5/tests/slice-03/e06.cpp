#include <cstdio>
int main() {
    int x = 1, y = 2;
    const int* a[] = {&x, &y};
    for (const auto*& p : a) p = &y;
    std::printf("%d %d\n", *a[0], *a[1]);
}
