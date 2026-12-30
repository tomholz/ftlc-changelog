// A pointer to a member that two base classes have.
struct A { int x; };
struct B { int x; };
struct D : A, B {};
template <class T> concept HasX = requires { &T::x; };
int main() { return HasX<D> ? 1 : 0; }
