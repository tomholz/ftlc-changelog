#include <cstdio>
#include <string>
int main() {
    int n = 0; std::string s = "ab"; const char* c = "ab";
    std::printf("%d%d%d%d\n", noexcept(s.starts_with(c)), noexcept(s.ends_with(c)), noexcept(s.contains(c)), noexcept(s.find_first_of(c)));
    (void)n;
}
