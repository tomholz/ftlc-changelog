#include <cstdio>
#include <typeinfo>
struct B { virtual ~B() {} }; struct D : B { int k = 1; };
struct H { B& r; const B& c; };
B& get(D& d) { return d; }
template <class T> struct Ref { T& t; const char* name() { return typeid(t).name(); } bool same() { return typeid(t) == typeid(D); } };
int main() {
    D d; H h{d, d}; H* p = &h; B* arr[1] = {&d}; B& local = d;
    B&& rr = static_cast<B&&>(d);
    Ref<B> rf{d};
    auto l = [&r = h.r] { return typeid(r) == typeid(D); };
    auto s = [&] { return typeid(local) == typeid(D); };
    printf("%d%d%d%d%d%d%d%d%d%d\n", typeid(h.r) == typeid(D), typeid(p->c) == typeid(D), typeid(get(d)) == typeid(D), typeid(*arr[0]) == typeid(D),
        typeid(local) == typeid(D), typeid(rr) == typeid(D), rf.same(), l(), s(), typeid(*&h.r) == typeid(D));
}
