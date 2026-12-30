// Writing to a const local object through const_cast during constant evaluation.
constexpr int f() {
    const int x = 1;
    const_cast<int&>(x) = 2;
    return x;
}
constexpr int v = f();
int main() { return v; }
