#include <cstdio>
enum class Mode { off, on, both };
int code(Mode m);
int main() { std::printf("%d\n", code(Mode::both)); }
