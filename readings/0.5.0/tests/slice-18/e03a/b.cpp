struct K { int v; constexpr friend bool same(K a, K b) { return a.v == b.v; } };
int f(K k) { return same(k, K{3}); }
