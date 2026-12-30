#include <map>
#include <string>
#include <cstdio>
struct K { int k; bool operator<(const K& o) const { return k < o.k; } };
void use(const std::string& s) { std::printf("%s\n", s.c_str()); }
int main() {
    std::map<K, std::string> m;
    m.try_emplace(K{1}, "one");
    std::string v = "a value long enough for the heap, please";
    m.try_emplace(K{1}, std::move(v));
    use(v);
}
