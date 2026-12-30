#include <cstdio>
#include <cstdlib>
namespace app { int environ = 7; }
int main() { const char* h = std::getenv("LANG"); std::printf("%d %s\n", app::environ, h ? h : "none"); }
