struct A { enum E { X, Y }; int v; }; int fb(A); int main() { return fb(A{2}) - 2; }
