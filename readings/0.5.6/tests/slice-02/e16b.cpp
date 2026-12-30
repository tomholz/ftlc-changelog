#include <vector>
#include <string>
#include <cstdio>
struct N { operator std::size_t() const { return 1; } };
struct I { operator int() const { return 1; } };
enum class E { e };
#define C(name, ...) template <class T> concept name = requires(std::vector<int> v, const std::vector<int> cv, std::vector<int>::iterator it, T t) { __VA_ARGS__; };
C(A1, v.push_back(t)) C(A2, v.resize(t)) C(A3, v.reserve(t)) C(A4, v.erase(t)) C(A5, v.at(t)) C(A6, v[t]) C(A7, v.assign(t, 1)) C(A8, v.assign(2, t))
C(A9, v.insert(it, t)) C(B1, v.size(t)) C(B2, v.clear(t)) C(B3, v.pop_back(t)) C(B4, v.emplace_back(t)) C(B5, v.emplace(it, t)) C(B6, v.resize(1, t))
C(B7, v = t) C(B8, v.swap(t)) C(B9, std::vector<int>(t)) C(D1, std::vector<int>(2, t)) C(D2, cv.push_back(t)) C(D3, v.begin(t)) C(D4, v.data(t)) C(D5, v.front(t))
C(D6, v += t)
template <class T> void row(const char* n) {
    std::printf("%s %d%d%d%d%d %d%d%d%d%d %d%d%d%d%d %d%d%d%d%d %d%d%d%d\n", n, A1<T>, A2<T>, A3<T>, A4<T>, A5<T>, A6<T>, A7<T>, A8<T>, A9<T>, B1<T>, B2<T>, B3<T>, B4<T>, B5<T>, B6<T>,
        B7<T>, B8<T>, B9<T>, D1<T>, D2<T>, D3<T>, D4<T>, D5<T>, D6<T>);
}
int main() { row<N>("N"); row<I>("I"); row<E>("E"); row<int>("int"); row<double>("double"); row<int*>("intp"); row<const char*>("ccp"); row<std::nullptr_t>("null");
    row<std::vector<int>>("vec"); row<std::vector<long>>("vecl"); row<std::string>("str"); row<std::vector<int>::iterator>("it"); }
