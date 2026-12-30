// Is the program loaded above 4 GB, and do addresses in code, data and tables still work there?
#include <cstdint>
#include <cstdio>
#include <cstdlib>
static int one(int x) { return x + 1; }
static int two(int x) { return x * 2; }
static int three(int x) { return x - 3; }
int (*table[])(int) = {one, two, three};
const char* names[] = {"one", "two", "three"};
int counter[4] = {5, 6, 7, 8};
__attribute__((noinline)) int pick(int k, int x) {
    switch (k) {
        case 0: return x * 3;
        case 1: return x ^ 21;
        case 2: return x / 5;
        case 3: return counter[x & 3];
        case 4: return x - 9;
        case 5: return x << 4;
        case 6: return x % 7;
        case 7: return one(x) * two(x);
        default: return -1;
    }
}
struct Base { virtual int f() { return 10; } virtual ~Base() {} };
struct Der : Base { int f() override { return 20; } };
int main(int argc, char**) {
    int sum = 0;
    for (int k = 0; k < 9; ++k) sum = sum * 3 + pick(k * argc, 40 + k);
    for (int k = 0; k < 3; ++k) std::printf("%s %d\n", names[k * argc], table[k * argc](10));
    Base* b = argc ? new Der : new Base;
    std::printf("%d %d\n", sum, b->f());
    delete b;
    std::printf("above 4 GB: %d\n", (std::uintptr_t)&counter > 0xffffffffu);
}
