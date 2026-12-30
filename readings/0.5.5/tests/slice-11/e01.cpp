// Shortest decimal text of doubles over all binary exponents, folded into one hash, plus round trips.
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <cstring>
int main() {
    std::uint64_t hash = 14695981039346656037u, seed = 1;
    int bad = 0;
    for (std::uint64_t e = 0; e < 2047; ++e)
        for (int i = 0; i < 40; ++i) {
            seed = seed * 6364136223846793005u + 1442695040888963407u;
            std::uint64_t bits = e << 52 | (i ? seed >> 12 : 0);
            double d, back = 0;
            std::memcpy(&d, &bits, 8);
            char b[64];
            auto r = std::to_chars(b, b + 64, d, std::chars_format::scientific);
            for (char* p = b; p < r.ptr; ++p) hash = (hash ^ (unsigned char)*p) * 1099511628211u;
            std::from_chars(b, r.ptr, back);
            bad += back != d;
        }
    std::printf("%016llx %d\n", (unsigned long long)hash, bad);
}
