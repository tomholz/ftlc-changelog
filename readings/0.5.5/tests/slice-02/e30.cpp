namespace a { extern "C" int same(int x) { return x; } }
namespace b { extern "C" int same(int x) { return x + 1; } }
int main() { return a::same(0); }
