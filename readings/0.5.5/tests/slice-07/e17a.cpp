#include <cstdio>
struct P { int x; char c; bool b; };
struct In { P p; int a[2]; double d; };
struct Str { char s[4]; };
int obj;
struct Ptr { int* p; };
template <P v> void f() { std::puts(__PRETTY_FUNCTION__); }
template <In v> void g() { std::puts(__PRETTY_FUNCTION__); }
template <Str v> void h() { std::puts(__PRETTY_FUNCTION__); }
template <Ptr v> void k() { std::puts(__PRETTY_FUNCTION__); }
int main() {
    f<P{1, 'a', true}>();
    g<In{{-2, 'b', false}, {3, 4}, 1.5}>();
    h<Str{"abc"}>();
    k<Ptr{&obj}>();
    k<Ptr{nullptr}>();
}
