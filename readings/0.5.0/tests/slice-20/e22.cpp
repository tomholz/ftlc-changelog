#include <cstdio>
#define F(T) int f(T) { return 1; }
F(char) F(signed char) F(unsigned char) F(unsigned short) F(unsigned) F(long) F(unsigned long) F(long long) F(unsigned long long)
F(float) F(double) F(long double) F(bool) F(wchar_t) F(char8_t) F(char16_t) F(char32_t)
int f(int) { return 2; }
int f(short, int);
short s = 1;
int before() { return f(s); }
int f(short, int = 5);
int after() { return f(s); }
int f(short, int) { return 3; }
int main() { std::printf("%d %d\n", before(), after()); }
