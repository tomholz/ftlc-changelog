#include <cstdio>
int main() {
    template for (constexpr auto n : {1, 2L, 'c'}) {
        if (sizeof n == 1) break;
        std::printf("%d ", (int)sizeof n);
    }
    std::puts("end");
}
