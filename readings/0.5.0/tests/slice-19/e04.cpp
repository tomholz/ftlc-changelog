#include <cstdio>
struct T {
    int k;
    T(int n) : k(n) { std::puts("made"); }
    ~T() { std::puts("destroyed"); }
    bool ok() const { return k > 0; }
};
int main() {
    __builtin_assume(T(3).ok());
    std::puts("end");
}
