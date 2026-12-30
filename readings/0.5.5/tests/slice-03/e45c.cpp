#include <cstdio>
enum { n = 3 };
template <class T> constexpr int cnt() { char a[n] = {}; return sizeof a; }
struct S { enum { n = 8 }; static int arr[]; };
int S::arr[cnt<int>()] = {1};
int main() { std::printf("%d\n", cnt<int>()); }
