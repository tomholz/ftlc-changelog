#include <cstdio>
#include <random>
template <class G> void t() {
  int bad = 0;
  for (unsigned n : {0u, 1u, 5u, 311u, 312u, 313u, 623u, 624u, 625u, 1248u, 5000u}) {
    G a(9), b(9); a(); b(); a.discard(n); for (unsigned i = 0; i < n; i++) b();
    bad += !(a == b); bad += a() != b();
  }
  printf("%d ", bad);
}
int main() {
  t<std::mt19937>(); t<std::mt19937_64>(); t<std::minstd_rand0>(); t<std::minstd_rand>();
  t<std::linear_congruential_engine<unsigned, 1664525u, 1013904223u, 0u>>();
  t<std::linear_congruential_engine<unsigned long, 6364136223846793005ul, 1442695040888963407ul, 0ul>>();
  t<std::linear_congruential_engine<unsigned long, 6364136223846793005ul, 11ul, 18446744073709551557ul>>();
  puts("");
}
