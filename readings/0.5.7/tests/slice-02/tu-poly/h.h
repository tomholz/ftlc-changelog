struct Base { virtual ~Base() = default; virtual int go() = 0; };
template <class T> struct Outer {
    struct Inner : Base { T v = 1; int go() override { return v + help(); } virtual int help() { return 40; } };
};
