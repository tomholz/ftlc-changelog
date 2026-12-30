struct P { int x; };
constexpr int first(const P* p) { return *reinterpret_cast<const int*>(p); }
constexpr P p{7};
static_assert(first(&p) == 7);
constexpr const int* q = reinterpret_cast<const int*>(&p);
int main() { return *q - 7; }
