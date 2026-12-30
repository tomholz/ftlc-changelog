#include <cstdio>
int main() {
    int sum = 0;
    template for (constexpr int n : {1, 2, 3, 4}) {
        if (n == 3) continue;
        int a[n];
        sum += sizeof a / sizeof(int);
    }
    std::printf("%d\n", sum);
}
