#include <cstdio>
template <class A, class B> constexpr bool same = false;
template <class A> constexpr bool same<A, A> = true;
template <class T> using Bare = __remove_cvref(T);
int main() {
    std::printf("%d %d %d %d\n", same<__remove_cv(const int), int>, same<__remove_reference(const int &), const int>,
                same<Bare<const long &>, long>, same<__remove_pointer(int *const), int>);
}
