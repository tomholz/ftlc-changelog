template <class... T> int pick(T... t) { return t...[5]; }
template <class... T> using At = T...[-1];
int main() { return pick(1, 2); }
