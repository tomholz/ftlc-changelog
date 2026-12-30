#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sys/stat.h>
namespace fs = std::filesystem;
int main() {
    fs::create_directory("d");
    std::error_code ec;
    std::printf("%d ", int(fs::is_empty("d", ec)));
    std::ofstream("d/f") << 1;
    std::printf("%d ", int(fs::is_empty("d", ec)));
    chmod("d", 0);
    ec.clear();
    bool e = fs::is_empty("d", ec);
    std::printf("%d %d\n", int(e), ec.value());
    chmod("d", 0755);
}
