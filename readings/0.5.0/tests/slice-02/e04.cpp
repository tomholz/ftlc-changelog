// A vector that stores each field of a marked struct in an array of its own.
#include <cstdio>
struct [[soa::layout]] P { float x; int id; };
int main() {
    soa::Vector<P> v;
    v.push_back({1.5f, 7});
    v.push_back({2.5f, 8});
    v[0].id = 9;
    v.swap_remove(1);
    P p = v[0];
    std::printf("%zu %.1f %d %d\n", v.size(), p.x, p.id, v.id()[0]);
}
