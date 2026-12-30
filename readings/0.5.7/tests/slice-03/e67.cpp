#include <cstdio>
#include <string>
#include <vector>
struct Many {
    Many(const std::string&) = delete;
    int v = 1; Many() {}
};
int main() {
    const std::vector<int> v{1, 2}; const int* const p = v.data(); auto q = p; q++;
    const std::vector<std::string> w{"a"}; auto r = &w[0]; const std::string* const s = r; auto t = s; ++t;
    std::printf("%d %d\n", *q, int(t - s));
}
