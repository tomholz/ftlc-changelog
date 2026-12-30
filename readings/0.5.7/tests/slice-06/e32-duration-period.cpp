#include <chrono>
#include <cstdio>
#include <type_traits>
int main() {
  using D = std::chrono::duration<int, std::ratio<2, 4>>;
  std::printf("%d\n", std::is_same_v<D::period, std::ratio<1, 2>>);
}
