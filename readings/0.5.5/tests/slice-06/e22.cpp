// "using Base::name;" joins std::vector's or std::string's functions with the class's own overloads.
#include <cstdio>
#include <string>
#include <vector>
struct V : std::vector<int> {
    using std::vector<int>::push_back;
    using std::vector<int>::insert;
    void push_back(const char* s) { push_back((int)s[0]); }
    void insert(int a, int b, int c) { push_back(a + b + c); }
};
struct S : std::string {
    using std::string::append;
    S& append(int n) { append(std::to_string(n)); return *this; }
};
int main() {
    V v; v.push_back(1); v.push_back("a"); v.insert(v.begin(), 9); v.insert(1, 2, 3);
    for (int x : v) std::printf("%d ", x);
    S s; s.append("ab"); s.append(12); s.append(2, 'z');
    std::printf("%s\n", s.c_str());
}
