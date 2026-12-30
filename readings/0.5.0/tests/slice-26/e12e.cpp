struct A {
    template <class T> static int f(T, int& r) { return r - 2; }
};
int main() { return A::f(1, 2); }
