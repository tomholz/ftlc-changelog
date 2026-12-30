constexpr int f(int n) {
  switch (n) {
    int x;
    case 1: return x;
    default: x = n * 2; return x + 1;
  }
}
constexpr int v = f(1);
int main() { return v; }
