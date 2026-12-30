#include <cstdio>
alignas(32768) char big[64] = {1};
alignas(32768) char zero[64];
inline char* never() { return big + zero[1]; }
int main() { std::puts("ok"); }
