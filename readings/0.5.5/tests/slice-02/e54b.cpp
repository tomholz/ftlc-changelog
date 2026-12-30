#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std::ranges;
int main() { const std::vector<int> v{4, 2, 7}; printf("%d %d\n", max(v), min(v)); }
