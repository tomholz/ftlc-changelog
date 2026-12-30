#include <cstdio>
#include <future>
#include <system_error>
#include <type_traits>
int main() {
  std::printf("%d %d %d\n", std::is_base_of_v<std::false_type, std::is_error_code_enum<int>>,
              std::is_base_of_v<std::true_type, std::is_error_code_enum<std::future_errc>>,
              std::is_base_of_v<std::true_type, std::is_error_condition_enum<std::errc>>);
}
