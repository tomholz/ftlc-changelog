#include <cstdio>
template <class T> struct Outer {
    struct Inner {
        int get();
        struct Deep { int two(); };
    };
    using Alias = Inner;
    using Other = Inner;
};
template <class T> int Outer<T>::Inner::get() { return int(sizeof(T)); }
template <class T> int Outer<T>::Inner::Deep::two() { return 2; }
int main() {
    Outer<int>::Alias a;
    Outer<int>::Inner::Deep d;
    std::printf("%d %d\n", a.get(), d.two());
}
