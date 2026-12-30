#include <string>
#include <cstdio>
struct ToS { operator std::string() const { return "S"; } };
struct ToP { operator const char*() const { return "P"; } };
struct ToC { operator char() const { return 'C'; } };
struct ToN { operator std::size_t() const { return 1; } };
template <class T> concept Append = requires(std::string s, T t) { s.append(t); };
template <class T> concept Push = requires(std::string s, T t) { s.push_back(t); };
template <class T> concept Assign = requires(std::string s, T t) { s.assign(t); };
template <class T> concept Find = requires(std::string s, T t) { s.find(t); };
template <class T> concept FirstOf = requires(std::string s, T t) { s.find_first_of(t); };
template <class T> concept Compare = requires(std::string s, T t) { s.compare(t); };
template <class T> concept Insert = requires(std::string s, T t) { s.insert(0u, t); };
template <class T> concept InsertIt = requires(std::string s, T t) { s.insert(s.begin(), t); };
template <class T> concept Substr = requires(std::string s, T t) { s.substr(t); };
template <class T> concept Erase = requires(std::string s, T t) { s.erase(t); };
template <class T> concept Resize = requires(std::string s, T t) { s.resize(t); };
template <class T> concept Resize2 = requires(std::string s, T t) { s.resize(1, t); };
template <class T> concept Reserve = requires(std::string s, T t) { s.reserve(t); };
template <class T> concept Starts = requires(std::string s, T t) { s.starts_with(t); };
template <class T> concept PlusEq = requires(std::string s, T t) { s += t; };
template <class T> concept Eq = requires(std::string s, T t) { s = t; };
template <class T> concept Size = requires(std::string s, T t) { s.size(t); };
template <class T> concept Clear = requires(std::string s, T t) { s.clear(t); };
template <class T> concept At = requires(std::string s, T t) { s.at(t); };
template <class T> concept Sub = requires(std::string s, T t) { s[t]; };
template <class T> concept Ctor2 = requires(T t) { std::string(t, 1); };
template <class T> concept CtorN = requires(T t) { std::string(2, t); };
template <class T> concept Swap = requires(std::string s, T t) { s.swap(t); };
enum U { u }; enum class E { e };
template <class T> void row(const char* n) {
    std::printf("%s %d%d%d%d%d %d%d%d%d%d %d%d%d%d%d %d%d%d%d%d %d%d%d\n", n, Append<T>, Push<T>, Assign<T>, Find<T>, FirstOf<T>,
        Compare<T>, Insert<T>, InsertIt<T>, Substr<T>, Erase<T>, Resize<T>, Resize2<T>, Reserve<T>, Starts<T>, PlusEq<T>,
        Eq<T>, Size<T>, Clear<T>, At<T>, Sub<T>, Ctor2<T>, CtorN<T>, Swap<T>);
}
int main() {
    row<ToS>("ToS"); row<ToP>("ToP"); row<ToC>("ToC"); row<U>("U"); row<E>("E"); row<int>("int");
    row<const char*>("ccp"); row<std::nullptr_t>("null"); row<int*>("intp"); row<std::string_view>("sv");
}
