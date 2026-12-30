struct P { int a, b; };
int main() { P p{1, 2}, q{3, 4}; auto [x, y](p, q); return x - 1; }
