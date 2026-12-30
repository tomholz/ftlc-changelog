#include <string>
#include <version>
#if !defined __cpp_constexpr_in_decltype || !defined __cpp_lib_flat_map || !defined __cpp_lib_mdspan || !defined __cpp_lib_generator \
 || !defined __cpp_lib_shared_mutex || !defined __cpp_lib_shared_ptr_arrays || !defined __cpp_lib_unwrap_ref || !defined __cpp_lib_string_udls
#error a feature-test macro is missing
#endif
int main() {}
