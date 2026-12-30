#include <time.h>
int b(void) { struct tm t = {0}; t.tm_year = 70; return t.tm_year; }
