#include <cstdio>
struct S { template <class T> static int never; template <class T> static T z; };
unsigned size() { return sizeof(S::never<int>) + sizeof(decltype(S::z<char>)); }
int get() { return S::z<int>; }
template <class T> T S::z = 3;
int main() { printf("%u %d\n", size(), get()); }
