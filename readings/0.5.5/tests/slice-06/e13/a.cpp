// Hardened mode: a subscript past the end of a vector.
#include <vector>
#include <string>
#include <cstdio>
#include <cstdlib>
int main(int argc, char**) {
    std::vector<int> v; v.reserve(8); v.push_back(1);
    std::printf("before\n"); std::fflush(stdout);
    v[argc + 1] = 3;
    std::printf("after\n");
}
