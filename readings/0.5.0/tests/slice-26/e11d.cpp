int f(char(*)[1]) { return 0; }
int f(char(*)[2]) { return 0; }
int f(char(*)[3]) { return 0; }
int f(char(*)[4]) { return 0; }
int f(char(*)[5]) { return 0; }
int f(char(*)[6]) { return 0; }
int f(char(*)[7]) { return 0; }
int f(char(*)[8]) { return 0; }
int f(char(*)[9]) { return 0; }
int f(char(*)[10]) { return 0; }
int f(char(*)[11]) { return 0; }
int f(char(*)[12]) { return 0; }
int f(char(*)[13]) { return 0; }
int f(char(*)[14]) { return 0; }
int f(char(*)[15]) { return 0; }
int f(char(*)[16]) { return 0; }
int f(char(*)[17]) { return 0; }
#include <cstdio>
namespace Z {}
int f(long) { return 1; }
int f(int, int) { return 2; }
int g() {
    int a, b;
    { int f(char(*)[1]); int f(char(*)[2]); int f(char(*)[3]); int f(char(*)[4]); int f(char(*)[5]); int f(char(*)[6]); int f(char(*)[7]); int f(char(*)[8]); int f(char(*)[9]); int f(char(*)[10]); int f(char(*)[11]); int f(char(*)[12]); int f(char(*)[13]); int f(char(*)[14]); int f(char(*)[15]); int f(char(*)[16]); int f(char(*)[17]); int f(long); int f(int, int = 0); a = f(1); }
    { int f(char(*)[1]); int f(char(*)[2]); int f(char(*)[3]); int f(char(*)[4]); int f(char(*)[5]); int f(char(*)[6]); int f(char(*)[7]); int f(char(*)[8]); int f(char(*)[9]); int f(char(*)[10]); int f(char(*)[11]); int f(char(*)[12]); int f(char(*)[13]); int f(char(*)[14]); int f(char(*)[15]); int f(char(*)[16]); int f(char(*)[17]); int f(long); int f(int, int); b = f(1); }
    return a * 10 + b;
}
int main() { std::printf("%d\n", g()); }
