#include <cstdio>
#include <list>
#include <ranges>
#include <type_traits>
namespace r = std::ranges;
using I = std::list<int>::iterator;
int main() {
  using U = r::subrange<I, I, r::subrange_kind::unsized>;
  using S = r::subrange<I, I, r::subrange_kind::sized>;
  std::printf("%d %d\n", std::is_constructible_v<S, S>, std::is_constructible_v<S, U>);
}
