#include "s.h"
int S::f(int n) {
    D k;
    if (n > 5) goto end;
    { D d; if (n > 3) goto end; }
end:
    return 2;
}
