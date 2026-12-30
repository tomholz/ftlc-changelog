#include <cstdio>
#include <string>
#include <variant>
static long pages() { long a = 0, b = 0; if (std::FILE *f = std::fopen("/proc/self/statm", "r")) { if (std::fscanf(f, "%ld %ld", &a, &b) != 2) b = 0; std::fclose(f); } return b; }
int main(int argc, char **) {
    std::variant<int, char> v = argc;
    long before = pages(), sum = 0;
    for (int i = 0; i < 2000; ++i)
        sum += long(std::visit([](auto x) { return std::string(20000, char('a' + x)); }, v).size());
    std::printf("%ld %s\n", sum, pages() - before > 5000 ? "memory grew" : "memory stayed");
}
