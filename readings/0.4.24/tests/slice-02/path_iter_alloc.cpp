#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <new>
static long count;
void* operator new(std::size_t n) { ++count; return std::malloc(n); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
int main() {
    std::filesystem::path p("/a/b/c/d/e/f/g/h");
    count = 0;
    int n = 0;
    for (auto i = p.begin(); i != p.end(); i++) ++n;
    std::printf("%d elements, allocations: %s\n", n, count == 0 ? "none" : count < 20 ? "under 20" : "20 or more");
}
