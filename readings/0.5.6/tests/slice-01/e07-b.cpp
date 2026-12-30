#include <cstdio>
int twice(int x) { return 2 * x; }
int (&pick(int))(int) { return twice; }
int main() {
    int (&(*fp)(int))(int) = pick;
    std::printf("%d\n", fp(0)(21));
}
