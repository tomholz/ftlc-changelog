#include <cmath>
#include <cstdio>
int main() {
    std::printf("%.6f %.6f %.6f %.6f %.6f %.6f\n", std::cyl_bessel_i(0.0, 1.5), std::cyl_bessel_j(1.0, 2.0),
                std::cyl_bessel_k(0.5, 1.0), std::cyl_neumann(0.0, 1.0), std::sph_bessel(1, 2.0), std::sph_neumann(1, 2.0));
    std::printf("%.4f %.4f\n", double(std::sph_besself(0, 1.0f)), double(std::cyl_neumannl(1.0L, 2.0L)));
}
