#include <iostream>
#include <random>
#include <type_traits>
int main() {
  std::cout << std::is_copy_constructible_v<std::seed_seq> << std::is_copy_assignable_v<std::seed_seq>
            << std::is_copy_constructible_v<std::random_device> << std::is_copy_assignable_v<std::random_device> << '\n';
}
