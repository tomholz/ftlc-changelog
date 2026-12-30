#pragma once
#include <version>
#ifdef __cpp_aggregate_bases
inline int f1() { return 1; }
#else
inline int f1() { return 0; }
#endif
#ifdef __cpp_aggregate_nsdmi
inline int f2() { return 1; }
#else
inline int f2() { return 0; }
#endif
#ifdef __cpp_aggregate_paren_init
inline int f3() { return 1; }
#else
inline int f3() { return 0; }
#endif
#ifdef __cpp_alias_templates
inline int f4() { return 1; }
#else
inline int f4() { return 0; }
#endif
#ifdef __cpp_aligned_new
inline int f5() { return 1; }
#else
inline int f5() { return 0; }
#endif
#ifdef __cpp_attributes
inline int f6() { return 1; }
#else
inline int f6() { return 0; }
#endif
#ifdef __cpp_auto_cast
inline int f7() { return 1; }
#else
inline int f7() { return 0; }
#endif
#ifdef __cpp_binary_literals
inline int f8() { return 1; }
#else
inline int f8() { return 0; }
#endif
#ifdef __cpp_capture_star_this
inline int f9() { return 1; }
#else
inline int f9() { return 0; }
#endif
#ifdef __cpp_char8_t
inline int f10() { return 1; }
#else
inline int f10() { return 0; }
#endif
#ifdef __cpp_concepts
inline int f11() { return 1; }
#else
inline int f11() { return 0; }
#endif
#ifdef __cpp_conditional_explicit
inline int f12() { return 1; }
#else
inline int f12() { return 0; }
#endif
#ifdef __cpp_consteval
inline int f13() { return 1; }
#else
inline int f13() { return 0; }
#endif
#ifdef __cpp_constexpr
inline int f14() { return 1; }
#else
inline int f14() { return 0; }
#endif
#ifdef __cpp_constexpr_dynamic_alloc
inline int f15() { return 1; }
#else
inline int f15() { return 0; }
#endif
#ifdef __cpp_constinit
inline int f16() { return 1; }
#else
inline int f16() { return 0; }
#endif
#ifdef __cpp_contracts
inline int f17() { return 1; }
#else
inline int f17() { return 0; }
#endif
#ifdef __cpp_decltype
inline int f18() { return 1; }
#else
inline int f18() { return 0; }
#endif
#ifdef __cpp_decltype_auto
inline int f19() { return 1; }
#else
inline int f19() { return 0; }
#endif
#ifdef __cpp_deduction_guides
inline int f20() { return 1; }
#else
inline int f20() { return 0; }
#endif
#ifdef __cpp_delegating_constructors
inline int f21() { return 1; }
#else
inline int f21() { return 0; }
#endif
#ifdef __cpp_designated_initializers
inline int f22() { return 1; }
#else
inline int f22() { return 0; }
#endif
#ifdef __cpp_digit_separators
inline int f23() { return 1; }
#else
inline int f23() { return 0; }
#endif
#ifdef __cpp_enumerator_attributes
inline int f24() { return 1; }
#else
inline int f24() { return 0; }
#endif
#ifdef __cpp_exceptions
inline int f25() { return 1; }
#else
inline int f25() { return 0; }
#endif
#ifdef __cpp_explicit_this_parameter
inline int f26() { return 1; }
#else
inline int f26() { return 0; }
#endif
#ifdef __cpp_fold_expressions
inline int f27() { return 1; }
#else
inline int f27() { return 0; }
#endif
#ifdef __cpp_generic_lambdas
inline int f28() { return 1; }
#else
inline int f28() { return 0; }
#endif
#ifdef __cpp_guaranteed_copy_elision
inline int f29() { return 1; }
#else
inline int f29() { return 0; }
#endif
#ifdef __cpp_hex_float
inline int f30() { return 1; }
#else
inline int f30() { return 0; }
#endif
#ifdef __cpp_if_consteval
inline int f31() { return 1; }
#else
inline int f31() { return 0; }
#endif
#ifdef __cpp_if_constexpr
inline int f32() { return 1; }
#else
inline int f32() { return 0; }
#endif
#ifdef __cpp_impl_coroutine
inline int f33() { return 1; }
#else
inline int f33() { return 0; }
#endif
#ifdef __cpp_impl_destroying_delete
inline int f34() { return 1; }
#else
inline int f34() { return 0; }
#endif
#ifdef __cpp_implicit_move
inline int f35() { return 1; }
#else
inline int f35() { return 0; }
#endif
#ifdef __cpp_impl_three_way_comparison
inline int f36() { return 1; }
#else
inline int f36() { return 0; }
#endif
#ifdef __cpp_inheriting_constructors
inline int f37() { return 1; }
#else
inline int f37() { return 0; }
#endif
#ifdef __cpp_init_captures
inline int f38() { return 1; }
#else
inline int f38() { return 0; }
#endif
#ifdef __cpp_initializer_lists
inline int f39() { return 1; }
#else
inline int f39() { return 0; }
#endif
#ifdef __cpp_inline_variables
inline int f40() { return 1; }
#else
inline int f40() { return 0; }
#endif
#ifdef __cpp_lambdas
inline int f41() { return 1; }
#else
inline int f41() { return 0; }
#endif
#ifdef __cpp_lib_allocate_at_least
inline int f42() { return 1; }
#else
inline int f42() { return 0; }
#endif
#ifdef __cpp_lib_allocator_traits_is_always_equal
inline int f43() { return 1; }
#else
inline int f43() { return 0; }
#endif
#ifdef __cpp_lib_any
inline int f44() { return 1; }
#else
inline int f44() { return 0; }
#endif
#ifdef __cpp_lib_apply
inline int f45() { return 1; }
#else
inline int f45() { return 0; }
#endif
#ifdef __cpp_lib_as_const
inline int f46() { return 1; }
#else
inline int f46() { return 0; }
#endif
#ifdef __cpp_lib_assume_aligned
inline int f47() { return 1; }
#else
inline int f47() { return 0; }
#endif
#ifdef __cpp_lib_atomic_flag_test
inline int f48() { return 1; }
#else
inline int f48() { return 0; }
#endif
#ifdef __cpp_lib_atomic_float
inline int f49() { return 1; }
#else
inline int f49() { return 0; }
#endif
#ifdef __cpp_lib_atomic_is_always_lock_free
inline int f50() { return 1; }
#else
inline int f50() { return 0; }
#endif
#ifdef __cpp_lib_atomic_lock_free_type_aliases
inline int f51() { return 1; }
#else
inline int f51() { return 0; }
#endif
#ifdef __cpp_lib_atomic_ref
inline int f52() { return 1; }
#else
inline int f52() { return 0; }
#endif
#ifdef __cpp_lib_atomic_shared_ptr
inline int f53() { return 1; }
#else
inline int f53() { return 0; }
#endif
#ifdef __cpp_lib_atomic_value_initialization
inline int f54() { return 1; }
#else
inline int f54() { return 0; }
#endif
#ifdef __cpp_lib_atomic_wait
inline int f55() { return 1; }
#else
inline int f55() { return 0; }
#endif
#ifdef __cpp_lib_barrier
inline int f56() { return 1; }
#else
inline int f56() { return 0; }
#endif
#ifdef __cpp_lib_bind_back
inline int f57() { return 1; }
#else
inline int f57() { return 0; }
#endif
#ifdef __cpp_lib_bind_front
inline int f58() { return 1; }
#else
inline int f58() { return 0; }
#endif
#ifdef __cpp_lib_bit_cast
inline int f59() { return 1; }
#else
inline int f59() { return 0; }
#endif
#ifdef __cpp_lib_bitops
inline int f60() { return 1; }
#else
inline int f60() { return 0; }
#endif
#ifdef __cpp_lib_bool_constant
inline int f61() { return 1; }
#else
inline int f61() { return 0; }
#endif
#ifdef __cpp_lib_bounded_array_traits
inline int f62() { return 1; }
#else
inline int f62() { return 0; }
#endif
#ifdef __cpp_lib_byte
inline int f63() { return 1; }
#else
inline int f63() { return 0; }
#endif
#ifdef __cpp_lib_byteswap
inline int f64() { return 1; }
#else
inline int f64() { return 0; }
#endif
#ifdef __cpp_lib_char8_t
inline int f65() { return 1; }
#else
inline int f65() { return 0; }
#endif
#ifdef __cpp_lib_chrono
inline int f66() { return 1; }
#else
inline int f66() { return 0; }
#endif
#ifdef __cpp_lib_clamp
inline int f67() { return 1; }
#else
inline int f67() { return 0; }
#endif
#ifdef __cpp_lib_complex_udls
inline int f68() { return 1; }
#else
inline int f68() { return 0; }
#endif
#ifdef __cpp_lib_concepts
inline int f69() { return 1; }
#else
inline int f69() { return 0; }
#endif
#ifdef __cpp_lib_constexpr_algorithms
inline int f70() { return 1; }
#else
inline int f70() { return 0; }
#endif
#ifdef __cpp_lib_constexpr_charconv
inline int f71() { return 1; }
#else
inline int f71() { return 0; }
#endif
#ifdef __cpp_lib_constexpr_complex
inline int f72() { return 1; }
#else
inline int f72() { return 0; }
#endif
#ifdef __cpp_lib_constexpr_numeric
inline int f73() { return 1; }
#else
inline int f73() { return 0; }
#endif
#ifdef __cpp_lib_constexpr_tuple
inline int f74() { return 1; }
#else
inline int f74() { return 0; }
#endif
#ifdef __cpp_lib_constexpr_typeinfo
inline int f75() { return 1; }
#else
inline int f75() { return 0; }
#endif
#ifdef __cpp_lib_constexpr_utility
inline int f76() { return 1; }
#else
inline int f76() { return 0; }
#endif
#ifdef __cpp_lib_constexpr_vector
inline int f77() { return 1; }
#else
inline int f77() { return 0; }
#endif
#ifdef __cpp_lib_constrained_equality
inline int f78() { return 1; }
#else
inline int f78() { return 0; }
#endif
#ifdef __cpp_lib_contracts
inline int f79() { return 1; }
#else
inline int f79() { return 0; }
#endif
#ifdef __cpp_lib_coroutine
inline int f80() { return 1; }
#else
inline int f80() { return 0; }
#endif
#ifdef __cpp_lib_destroying_delete
inline int f81() { return 1; }
#else
inline int f81() { return 0; }
#endif
#ifdef __cpp_lib_endian
inline int f82() { return 1; }
#else
inline int f82() { return 0; }
#endif
#ifdef __cpp_lib_erase_if
inline int f83() { return 1; }
#else
inline int f83() { return 0; }
#endif
#ifdef __cpp_lib_exchange_function
inline int f84() { return 1; }
#else
inline int f84() { return 0; }
#endif
#ifdef __cpp_lib_execution
inline int f85() { return 1; }
#else
inline int f85() { return 0; }
#endif
#ifdef __cpp_lib_expected
inline int f86() { return 1; }
#else
inline int f86() { return 0; }
#endif
#ifdef __cpp_lib_filesystem
inline int f87() { return 1; }
#else
inline int f87() { return 0; }
#endif
#ifdef __cpp_lib_format
inline int f88() { return 1; }
#else
inline int f88() { return 0; }
#endif
#ifdef __cpp_lib_formatters
inline int f89() { return 1; }
#else
inline int f89() { return 0; }
#endif
#ifdef __cpp_lib_forward_like
inline int f90() { return 1; }
#else
inline int f90() { return 0; }
#endif
#ifdef __cpp_lib_gcd_lcm
inline int f91() { return 1; }
#else
inline int f91() { return 0; }
#endif
#ifdef __cpp_lib_generic_associative_lookup
inline int f92() { return 1; }
#else
inline int f92() { return 0; }
#endif
#ifdef __cpp_lib_generic_unordered_lookup
inline int f93() { return 1; }
#else
inline int f93() { return 0; }
#endif
#ifdef __cpp_lib_hardware_interference_size
inline int f94() { return 1; }
#else
inline int f94() { return 0; }
#endif
#ifdef __cpp_lib_has_unique_object_representations
inline int f95() { return 1; }
#else
inline int f95() { return 0; }
#endif
#ifdef __cpp_lib_hypot
inline int f96() { return 1; }
#else
inline int f96() { return 0; }
#endif
#ifdef __cpp_lib_integer_comparison_functions
inline int f97() { return 1; }
#else
inline int f97() { return 0; }
#endif
#ifdef __cpp_lib_integer_sequence
inline int f98() { return 1; }
#else
inline int f98() { return 0; }
#endif
#ifdef __cpp_lib_integral_constant_callable
inline int f99() { return 1; }
#else
inline int f99() { return 0; }
#endif
#ifdef __cpp_lib_interpolate
inline int f100() { return 1; }
#else
inline int f100() { return 0; }
#endif
#ifdef __cpp_lib_int_pow2
inline int f101() { return 1; }
#else
inline int f101() { return 0; }
#endif
#ifdef __cpp_lib_invoke
inline int f102() { return 1; }
#else
inline int f102() { return 0; }
#endif
#ifdef __cpp_lib_invoke_r
inline int f103() { return 1; }
#else
inline int f103() { return 0; }
#endif
#ifdef __cpp_lib_ios_noreplace
inline int f104() { return 1; }
#else
inline int f104() { return 0; }
#endif
#ifdef __cpp_lib_is_aggregate
inline int f105() { return 1; }
#else
inline int f105() { return 0; }
#endif
#ifdef __cpp_lib_is_constant_evaluated
inline int f106() { return 1; }
#else
inline int f106() { return 0; }
#endif
#ifdef __cpp_lib_is_final
inline int f107() { return 1; }
#else
inline int f107() { return 0; }
#endif
#ifdef __cpp_lib_is_invocable
inline int f108() { return 1; }
#else
inline int f108() { return 0; }
#endif
#ifdef __cpp_lib_is_layout_compatible
inline int f109() { return 1; }
#else
inline int f109() { return 0; }
#endif
#ifdef __cpp_lib_is_nothrow_convertible
inline int f110() { return 1; }
#else
inline int f110() { return 0; }
#endif
#ifdef __cpp_lib_is_null_pointer
inline int f111() { return 1; }
#else
inline int f111() { return 0; }
#endif
#ifdef __cpp_lib_is_pointer_interconvertible
inline int f112() { return 1; }
#else
inline int f112() { return 0; }
#endif
#ifdef __cpp_lib_is_scoped_enum
inline int f113() { return 1; }
#else
inline int f113() { return 0; }
#endif
#ifdef __cpp_lib_is_swappable
inline int f114() { return 1; }
#else
inline int f114() { return 0; }
#endif
#ifdef __cpp_lib_jthread
inline int f115() { return 1; }
#else
inline int f115() { return 0; }
#endif
#ifdef __cpp_lib_latch
inline int f116() { return 1; }
#else
inline int f116() { return 0; }
#endif
#ifdef __cpp_lib_launder
inline int f117() { return 1; }
#else
inline int f117() { return 0; }
#endif
#ifdef __cpp_lib_logical_traits
inline int f118() { return 1; }
#else
inline int f118() { return 0; }
#endif
#ifdef __cpp_lib_make_from_tuple
inline int f119() { return 1; }
#else
inline int f119() { return 0; }
#endif
#ifdef __cpp_lib_make_unique
inline int f120() { return 1; }
#else
inline int f120() { return 0; }
#endif
#ifdef __cpp_lib_map_try_emplace
inline int f121() { return 1; }
#else
inline int f121() { return 0; }
#endif
#ifdef __cpp_lib_math_constants
inline int f122() { return 1; }
#else
inline int f122() { return 0; }
#endif
#ifdef __cpp_lib_memory_resource
inline int f123() { return 1; }
#else
inline int f123() { return 0; }
#endif
#ifdef __cpp_lib_move_only_function
inline int f124() { return 1; }
#else
inline int f124() { return 0; }
#endif
#ifdef __cpp_lib_node_extract
inline int f125() { return 1; }
#else
inline int f125() { return 0; }
#endif
#ifdef __cpp_lib_nonmember_container_access
inline int f126() { return 1; }
#else
inline int f126() { return 0; }
#endif
#ifdef __cpp_lib_not_fn
inline int f127() { return 1; }
#else
inline int f127() { return 0; }
#endif
#ifdef __cpp_lib_optional
inline int f128() { return 1; }
#else
inline int f128() { return 0; }
#endif
#ifdef __cpp_lib_out_ptr
inline int f129() { return 1; }
#else
inline int f129() { return 0; }
#endif
#ifdef __cpp_lib_parallel_algorithm
inline int f130() { return 1; }
#else
inline int f130() { return 0; }
#endif
#ifdef __cpp_lib_polymorphic_allocator
inline int f131() { return 1; }
#else
inline int f131() { return 0; }
#endif
#ifdef __cpp_lib_print
inline int f132() { return 1; }
#else
inline int f132() { return 0; }
#endif
#ifdef __cpp_lib_quoted_string_io
inline int f133() { return 1; }
#else
inline int f133() { return 0; }
#endif
#ifdef __cpp_lib_ranges
inline int f134() { return 1; }
#else
inline int f134() { return 0; }
#endif
#ifdef __cpp_lib_ranges_as_const
inline int f135() { return 1; }
#else
inline int f135() { return 0; }
#endif
#ifdef __cpp_lib_ranges_as_rvalue
inline int f136() { return 1; }
#else
inline int f136() { return 0; }
#endif
#ifdef __cpp_lib_ranges_cartesian_product
inline int f137() { return 1; }
#else
inline int f137() { return 0; }
#endif
#ifdef __cpp_lib_ranges_chunk
inline int f138() { return 1; }
#else
inline int f138() { return 0; }
#endif
#ifdef __cpp_lib_ranges_chunk_by
inline int f139() { return 1; }
#else
inline int f139() { return 0; }
#endif
#ifdef __cpp_lib_ranges_contains
inline int f140() { return 1; }
#else
inline int f140() { return 0; }
#endif
#ifdef __cpp_lib_ranges_enumerate
inline int f141() { return 1; }
#else
inline int f141() { return 0; }
#endif
#ifdef __cpp_lib_ranges_find_last
inline int f142() { return 1; }
#else
inline int f142() { return 0; }
#endif
#ifdef __cpp_lib_ranges_fold
inline int f143() { return 1; }
#else
inline int f143() { return 0; }
#endif
#ifdef __cpp_lib_ranges_iota
inline int f144() { return 1; }
#else
inline int f144() { return 0; }
#endif
#ifdef __cpp_lib_ranges_join_with
inline int f145() { return 1; }
#else
inline int f145() { return 0; }
#endif
#ifdef __cpp_lib_ranges_repeat
inline int f146() { return 1; }
#else
inline int f146() { return 0; }
#endif
#ifdef __cpp_lib_ranges_slide
inline int f147() { return 1; }
#else
inline int f147() { return 0; }
#endif
#ifdef __cpp_lib_ranges_stride
inline int f148() { return 1; }
#else
inline int f148() { return 0; }
#endif
#ifdef __cpp_lib_ranges_to_container
inline int f149() { return 1; }
#else
inline int f149() { return 0; }
#endif
#ifdef __cpp_lib_ranges_zip
inline int f150() { return 1; }
#else
inline int f150() { return 0; }
#endif
#ifdef __cpp_lib_reference_from_temporary
inline int f151() { return 1; }
#else
inline int f151() { return 0; }
#endif
#ifdef __cpp_lib_remove_cvref
inline int f152() { return 1; }
#else
inline int f152() { return 0; }
#endif
#ifdef __cpp_lib_replaceable_contract_violation_handler
inline int f153() { return 1; }
#else
inline int f153() { return 0; }
#endif
#ifdef __cpp_lib_result_of_sfinae
inline int f154() { return 1; }
#else
inline int f154() { return 0; }
#endif
#ifdef __cpp_lib_sample
inline int f155() { return 1; }
#else
inline int f155() { return 0; }
#endif
#ifdef __cpp_lib_saturation_arithmetic
inline int f156() { return 1; }
#else
inline int f156() { return 0; }
#endif
#ifdef __cpp_lib_scoped_lock
inline int f157() { return 1; }
#else
inline int f157() { return 0; }
#endif
#ifdef __cpp_lib_semaphore
inline int f158() { return 1; }
#else
inline int f158() { return 0; }
#endif
#ifdef __cpp_lib_shift
inline int f159() { return 1; }
#else
inline int f159() { return 0; }
#endif
#ifdef __cpp_lib_source_location
inline int f160() { return 1; }
#else
inline int f160() { return 0; }
#endif
#ifdef __cpp_lib_span
inline int f161() { return 1; }
#else
inline int f161() { return 0; }
#endif
#ifdef __cpp_lib_spanstream
inline int f162() { return 1; }
#else
inline int f162() { return 0; }
#endif
#ifdef __cpp_lib_ssize
inline int f163() { return 1; }
#else
inline int f163() { return 0; }
#endif
#ifdef __cpp_lib_starts_ends_with
inline int f164() { return 1; }
#else
inline int f164() { return 0; }
#endif
#ifdef __cpp_lib_stdatomic_h
inline int f165() { return 1; }
#else
inline int f165() { return 0; }
#endif
#ifdef __cpp_lib_string_contains
inline int f166() { return 1; }
#else
inline int f166() { return 0; }
#endif
#ifdef __cpp_lib_string_resize_and_overwrite
inline int f167() { return 1; }
#else
inline int f167() { return 0; }
#endif
#ifdef __cpp_lib_string_view
inline int f168() { return 1; }
#else
inline int f168() { return 0; }
#endif
#ifdef __cpp_lib_syncbuf
inline int f169() { return 1; }
#else
inline int f169() { return 0; }
#endif
#ifdef __cpp_lib_three_way_comparison
inline int f170() { return 1; }
#else
inline int f170() { return 0; }
#endif
#ifdef __cpp_lib_to_address
inline int f171() { return 1; }
#else
inline int f171() { return 0; }
#endif
#ifdef __cpp_lib_to_array
inline int f172() { return 1; }
#else
inline int f172() { return 0; }
#endif
#ifdef __cpp_lib_to_chars
inline int f173() { return 1; }
#else
inline int f173() { return 0; }
#endif
#ifdef __cpp_lib_to_underlying
inline int f174() { return 1; }
#else
inline int f174() { return 0; }
#endif
#ifdef __cpp_lib_transformation_trait_aliases
inline int f175() { return 1; }
#else
inline int f175() { return 0; }
#endif
#ifdef __cpp_lib_transparent_operators
inline int f176() { return 1; }
#else
inline int f176() { return 0; }
#endif
#ifdef __cpp_lib_tuple_element_t
inline int f177() { return 1; }
#else
inline int f177() { return 0; }
#endif
#ifdef __cpp_lib_tuple_like
inline int f178() { return 1; }
#else
inline int f178() { return 0; }
#endif
#ifdef __cpp_lib_tuples_by_type
inline int f179() { return 1; }
#else
inline int f179() { return 0; }
#endif
#ifdef __cpp_lib_type_identity
inline int f180() { return 1; }
#else
inline int f180() { return 0; }
#endif
#ifdef __cpp_lib_type_trait_variable_templates
inline int f181() { return 1; }
#else
inline int f181() { return 0; }
#endif
#ifdef __cpp_lib_uncaught_exceptions
inline int f182() { return 1; }
#else
inline int f182() { return 0; }
#endif
#ifdef __cpp_lib_unordered_map_try_emplace
inline int f183() { return 1; }
#else
inline int f183() { return 0; }
#endif
#ifdef __cpp_lib_unreachable
inline int f184() { return 1; }
#else
inline int f184() { return 0; }
#endif
#ifdef __cpp_lib_variant
inline int f185() { return 1; }
#else
inline int f185() { return 0; }
#endif
#ifdef __cpp_lib_void_t
inline int f186() { return 1; }
#else
inline int f186() { return 0; }
#endif
#ifdef __cpp_multidimensional_subscript
inline int f187() { return 1; }
#else
inline int f187() { return 0; }
#endif
#ifdef __cpp_namespace_attributes
inline int f188() { return 1; }
#else
inline int f188() { return 0; }
#endif
#ifdef __cpp_nested_namespace_definitions
inline int f189() { return 1; }
#else
inline int f189() { return 0; }
#endif
#ifdef __cpp_noexcept_function_type
inline int f190() { return 1; }
#else
inline int f190() { return 0; }
#endif
#ifdef __cpp_nontype_template_args
inline int f191() { return 1; }
#else
inline int f191() { return 0; }
#endif
#ifdef __cpp_nontype_template_parameter_auto
inline int f192() { return 1; }
#else
inline int f192() { return 0; }
#endif
#ifdef __cpp_nsdmi
inline int f193() { return 1; }
#else
inline int f193() { return 0; }
#endif
#ifdef __cpp_range_based_for
inline int f194() { return 1; }
#else
inline int f194() { return 0; }
#endif
#ifdef __cpp_raw_strings
inline int f195() { return 1; }
#else
inline int f195() { return 0; }
#endif
#ifdef __cpp_ref_qualifiers
inline int f196() { return 1; }
#else
inline int f196() { return 0; }
#endif
#ifdef __cpp_return_type_deduction
inline int f197() { return 1; }
#else
inline int f197() { return 0; }
#endif
#ifdef __cpp_rtti
inline int f198() { return 1; }
#else
inline int f198() { return 0; }
#endif
#ifdef __cpp_rvalue_references
inline int f199() { return 1; }
#else
inline int f199() { return 0; }
#endif
#ifdef __cpp_sized_deallocation
inline int f200() { return 1; }
#else
inline int f200() { return 0; }
#endif
#ifdef __cpp_size_t_suffix
inline int f201() { return 1; }
#else
inline int f201() { return 0; }
#endif
#ifdef __cpp_static_assert
inline int f202() { return 1; }
#else
inline int f202() { return 0; }
#endif
#ifdef __cpp_static_call_operator
inline int f203() { return 1; }
#else
inline int f203() { return 0; }
#endif
#ifdef __cpp_structured_bindings
inline int f204() { return 1; }
#else
inline int f204() { return 0; }
#endif
#ifdef __cpp_template_template_args
inline int f205() { return 1; }
#else
inline int f205() { return 0; }
#endif
#ifdef __cpp_threadsafe_static_init
inline int f206() { return 1; }
#else
inline int f206() { return 0; }
#endif
#ifdef __cpp_unicode_characters
inline int f207() { return 1; }
#else
inline int f207() { return 0; }
#endif
#ifdef __cpp_unicode_literals
inline int f208() { return 1; }
#else
inline int f208() { return 0; }
#endif
#ifdef __cpp_user_defined_literals
inline int f209() { return 1; }
#else
inline int f209() { return 0; }
#endif
#ifdef __cpp_using_enum
inline int f210() { return 1; }
#else
inline int f210() { return 0; }
#endif
#ifdef __cpp_variable_templates
inline int f211() { return 1; }
#else
inline int f211() { return 0; }
#endif
#ifdef __cpp_variadic_templates
inline int f212() { return 1; }
#else
inline int f212() { return 0; }
#endif
#ifdef __cpp_variadic_using
inline int f213() { return 1; }
#else
inline int f213() { return 0; }
#endif
