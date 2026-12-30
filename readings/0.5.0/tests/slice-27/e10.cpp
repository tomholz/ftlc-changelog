// An alias template named like a template of the enclosing namespace, used again while it is being expanded.
#include <cstdio>
template <class T> struct Box { using inner = typename T::inner; };
namespace n {
template <class T> using Box = typename Box<T>::inner;
struct Leaf { using inner = int; };
template <class T> struct Wrap { using inner = Box<T>*; };
}
template <class T> constexpr bool is_int_ptr = false;
template <> constexpr bool is_int_ptr<int*> = true;
int main() { std::printf("%d\n", is_int_ptr<n::Box<n::Wrap<n::Leaf>>>); }
