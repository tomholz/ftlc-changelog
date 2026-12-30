int fi(int); int fd(double);
template <int (*F)(int)> int g() { return 1; }
template <int (*F)(double)> int g() { return 2; }
int main() { int (*p)() = &g<fi>; int (*q)() = &g<fd>; return p() == 1 && q() == 2 ? 0 : 1; }
int fi(int) { return 0; }
int fd(double) { return 0; }
