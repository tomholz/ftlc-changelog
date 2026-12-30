template <class... T> struct L { T...[0] first; };
int main() { L<int, double> l{4}; return l.first - 4; }
