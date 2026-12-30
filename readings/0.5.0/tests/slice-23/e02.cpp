// Shift count equal to the width of __int128 in a constant expression.
constexpr unsigned __int128 shl(unsigned __int128 v, int n) { return v << n; }
constexpr unsigned __int128 x = shl(1, 128);
int main() {  }
