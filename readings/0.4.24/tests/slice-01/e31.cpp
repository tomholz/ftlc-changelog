struct L { int v; };
struct X { int v; X(int x) : v(x) {} };
bool operator==(L, long) { return true; }
bool operator==(L, double) { return true; }
bool operator==(X, L) { return false; }
int main() { return L{1} == 1; }
