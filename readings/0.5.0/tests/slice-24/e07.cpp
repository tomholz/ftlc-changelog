struct Base {
    int v;
    constexpr Base() : v(ask()) {}
    constexpr int ask() { return get(); }
    constexpr virtual int get() const = 0;
};
struct Derived : Base {
    constexpr int get() const override { return 3; }
};
constexpr int make() { Derived d; return d.v; }
constexpr int value = make();
int main() { return value; }
