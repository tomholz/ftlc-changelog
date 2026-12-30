#include <cstdio>
enum { n = 3 };
template <class T> constexpr int cnt() { char a[n] = {}; return sizeof a; }
struct S { enum { n = 8 }; static int arr[cnt<int>()]; int f(char (*)[cnt<long>()]); };
int S::arr[cnt<int>()] = {1};
int main() { std::printf("%d %d\n", (int)(sizeof S::arr / sizeof(int)), S::arr[0]); }
