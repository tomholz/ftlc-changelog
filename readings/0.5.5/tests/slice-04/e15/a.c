#include <string.h>
int describe(char* b) { return strerror_r(2, b, 64); }
