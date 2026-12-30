#include <cstdio>
#include <cstdlib>
#include <string>
template <class T> struct Mine {
    using value_type = T;
    int tag = 0;
    Mine() = default;
    template <class U> Mine(const Mine<U>&) {}
    T* allocate(std::size_t n) { return static_cast<T*>(std::malloc(n * sizeof(T))); }
    void deallocate(T* p, std::size_t) { std::free(p); }
    template <class U> bool operator==(const Mine<U>&) const { return true; }
};
struct Name : std::basic_string<char, std::char_traits<char>, Mine<char>> {
    using basic_string::basic_string;
};
template <class C, class Tr, class A> int len(const std::basic_string<C, Tr, A>& s) { return int(s.size()); }
int main() {
    Name n("four");
    std::printf("%d\n", len(n));
}
