#include <cstdio>
#include <memory>
#include <scoped_allocator>
#include <type_traits>
using A = std::scoped_allocator_adaptor<std::allocator<int>>;
using B = std::scoped_allocator_adaptor<std::allocator<int>, std::allocator<char>>;
int main() {
  std::printf("%d %d %d\n", std::is_same_v<A::pointer, int*>, std::is_same_v<B::const_void_pointer, const void*>,
              int(sizeof(A::size_type) + sizeof(B::difference_type)));
}
