#include <version>
#include <cstdio>
#define P(m) printf(#m " %ld\n", (long)m);
int main() {
    P(__cpp_constexpr) P(__cpp_concepts) P(__cpp_generic_lambdas) P(__cpp_init_captures) P(__cpp_deduction_guides)
    P(__cpp_inheriting_constructors) P(__cpp_multidimensional_subscript)
    P(__cpp_lib_optional) P(__cpp_lib_string_view) P(__cpp_lib_format) P(__cpp_lib_expected) P(__cpp_lib_concepts)
    P(__cpp_lib_variant) P(__cpp_lib_ranges)
}
