#include <functional>
#include <cstdio>
#include <type_traits>
struct F {
  bool operator()() & = delete;
  bool operator()() const& { return true; }
};
int main() {
  using N = decltype(std::not_fn(F{}));
  std::printf("%d %d\n", std::is_invocable_v<N&>, std::is_invocable_v<const N&>);
}
