#include <cstdio>
struct Q { static int s; static const char arr[4]; int n; }; int Q::s = 8; const char Q::arr[4] = "abc";
int k = 0; Q q; Q& gq() { ++k; return q; }
int main(int c, char**) { (c ? gq().s : q.n) = 6; int& r = c > 5 ? q.n : gq().s; r += 1; printf("%d %d %d\n", Q::s, k, (int)sizeof(c ? gq().arr : Q::arr)); }
