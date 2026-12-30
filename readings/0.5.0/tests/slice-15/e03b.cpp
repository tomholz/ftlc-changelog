#include <stdio.h>
int main() {
    int std\u00e9 = 1;
    extern int probe();
    printf("%d\n", probe() + std\u00e9);
    return 0;
}
namespace n {
int std\u00e9 = 1;
int get() { return ::std\u00e9; }
}
int probe() { return n::get(); }
