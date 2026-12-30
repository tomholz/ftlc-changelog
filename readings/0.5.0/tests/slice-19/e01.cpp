constexpr int peek() {
    int x = 5;
    unsigned* p = reinterpret_cast<unsigned*>(&x);
    return *p == 5u ? 1 : 0;
}
constexpr int v = peek();
int main() { return v - 1; }
