constexpr int early() { return nothing_here; }
template <class T> constexpr typename T::type pick(T) { return 1; }
static_assert(pick(1) == 1, "pick");
static_assert(early() == 1, "early");
static_assert(noexcept(pick(1)) && sizeof(pick(2)) == 1, "both");
int main() {}
