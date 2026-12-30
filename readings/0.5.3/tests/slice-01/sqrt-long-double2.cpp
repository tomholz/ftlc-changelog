#include <cmath>
#include <cstdio>
int main() { long double (*p)(long double) = std::sqrt; std::printf("%.19Lf\n", p(2.0L)); }
