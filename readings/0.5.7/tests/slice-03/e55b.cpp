struct Y { int v; };
struct Z { int v; };
bool operator==(const Y& a, const Z& b) { return a.v == b.v; }
bool operator!=(const Y& a, const Z& b) { return a.v != b.v; }
int main() { Y y{1}; Z z{1}; return z == y; }
