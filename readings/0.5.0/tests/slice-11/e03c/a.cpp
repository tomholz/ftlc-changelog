#include <climits>
#include <cstdio>
int main(int argc, char**) { volatile int big = INT_MAX - 1; int sum = big + argc; std::printf("%d\n", sum == INT_MAX); sum = big + 2 * argc; std::puts("after"); return sum == 0; }
