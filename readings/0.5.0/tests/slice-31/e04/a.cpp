// step is a small function template, called in the arms of an if chain that compares one variable with constants
struct S { unsigned a, b, c, d; };
template <class T> void step(T &s, unsigned k) {
    s.a += k; s.b ^= s.a; s.c += s.b << 3; s.d ^= s.c >> 5; s.a += s.d;
    s.b += s.a >> 2; s.c ^= s.b; s.d += k * 7;
}
int run(const unsigned char *op, int n, S &s) {
    int i = 0;
    for (; i < n; ++i) {
        unsigned char o = op[i];
        if (o == 11) step(s, 3);
        else if (o == 57) step(s, s.a);
        else if (o == 90) step(s, s.b);
        else s.a++;
    }
    return i;
}
