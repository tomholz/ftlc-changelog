struct S { int a, b; };
int main(int argc, char**) {
    int S::* run = argc > 1 ? &S::a : &S::b;
    constexpr int S::* fixed = run;
    S s{1, 2};
    return s.*fixed;
}
