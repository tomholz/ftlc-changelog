#include <stdio.h>
#include <string.h>
#include "h.h"
int main(void) { puts(strstr(where(), "link/h.h") ? "link" : strstr(where(), "real/h.h") ? "real" : "?"); return 0; }
