#include "s.h"
int log_ = 0;
__attribute__((weak)) int S::f(int n) {
    if (n > 5) goto end;
    { D d; if (n > 3) goto end; }
end:
    D e;
    return 1;
}
int main() { S s; int r = s.f(4); printf("%d %d\n", r, log_); }
