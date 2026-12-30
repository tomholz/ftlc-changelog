#include <cstdio>
enum class Out { a };
int trace(int n) { std::printf("operand %d\n", n); return n; }
Out left(int n) { trace(n); return Out::a; }
Out operator<<(Out o, int) { return o; }
Out operator,(Out o, int) { return o; }
bool operator&&(Out, int) { return true; }
int main() {
  (void)(left(1) << trace(2));
  (void)(left(3), trace(4));
  (void)(left(5) && trace(6));
}
