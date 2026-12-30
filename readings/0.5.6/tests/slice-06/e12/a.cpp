#include <vector>
struct X {};
int main() { std::vector<int> v; X x = v; X y = v.begin(); }
