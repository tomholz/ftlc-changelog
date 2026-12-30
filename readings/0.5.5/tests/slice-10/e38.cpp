#include <utility>
template <class T> concept Has = requires(T t) { std::to_underlying(t); };
enum class E : char {};
static_assert(Has<E>);
static_assert(!Has<int>);
int main() {}
