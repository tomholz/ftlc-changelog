// A static data member that is declared and used but never defined.
struct S { static int x; };
int main() { return S::x; }
