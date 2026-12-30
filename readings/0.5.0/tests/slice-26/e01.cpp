#include <cstdio>
#include <functional>
struct Count { int n; int operator()() { return ++n; } };
template <class T> bool inside(std::function<int()>& f) {
    char* o = reinterpret_cast<char*>(f.target<T>());
    char* p = reinterpret_cast<char*>(&f);
    return o >= p && o < p + sizeof f;
}
int main() {
    int k = 1;
    auto l = [k]() mutable { return ++k; };
    std::function<int()> a = l, b = Count{5};
    int r = a() + a() + b() + b();
    std::printf("%d %d %d\n", r, inside<decltype(l)>(a), inside<Count>(b));
}
