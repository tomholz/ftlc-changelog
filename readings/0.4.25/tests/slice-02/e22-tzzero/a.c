#include <stdio.h>
#include <time.h>
int main(void) { time_t t = 0; struct tm* x = localtime(&t); printf("%d %d\n", x->tm_year, x->tm_hour); }
