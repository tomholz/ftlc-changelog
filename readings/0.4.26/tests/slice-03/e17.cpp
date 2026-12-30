#include <cstdio>
#include <memory>
struct B { virtual ~B() {} int v = 1; };
struct D : B {};
struct Del {
  int id = 0;
  Del() = default;
  Del(int i) : id(i) {}
  Del(const Del& o) : id(o.id) { std::puts("copy"); }
  Del(Del&& o) : id(o.id) { std::puts("move"); }
  Del& operator=(const Del& o) { id = o.id; std::puts("copy="); return *this; }
  Del& operator=(Del&& o) { id = o.id; std::puts("move="); return *this; }
  void operator()(B* p) const { std::printf("del %d\n", id); delete p; }
};
int main() {
  Del d(3);
  std::unique_ptr<D, Del&> r(new D, d);
  std::unique_ptr<B, Del> b(std::move(r));
  std::unique_ptr<D, Del> s(new D, Del(4));
  std::unique_ptr<B, Del> c(std::move(s));
  std::unique_ptr<D, Del&> q(new D, d);
  c = std::move(q);
}
