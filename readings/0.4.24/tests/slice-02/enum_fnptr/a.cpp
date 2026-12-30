#include <cstdio>
enum class Color { red, green };
static int from_color(Color c) { return 100 + int(c); }
static int from_int(int c) { return 200 + c; }
extern "C" int c_side(int);
struct Any { static int pick(...) { return 1; } };
int main(int argc, char**) {
    int (*pc)(Color) = argc > 5 ? nullptr : from_color;
    int (*pi)(int) = argc > 5 ? nullptr : from_int;
    std::printf("%d %d %d\n", pc(Color::green), pi(2), c_side(3));
}
