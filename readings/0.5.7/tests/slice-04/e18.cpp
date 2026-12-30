// Variables of the program's own named environ, next to the library's.
#include <cstdio>
#include <cstdlib>
namespace N { int environ = 5; }
static int environ = 7;
int main() {
    setenv("SLICE04", "yes", 1);
    const char* v = getenv("SLICE04");
    std::printf("%d %d %s\n", N::environ, environ, v ? v : "none");
}
