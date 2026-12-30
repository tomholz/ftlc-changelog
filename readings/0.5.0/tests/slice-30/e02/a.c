unsigned long long sum(unsigned n) {
    unsigned long long s = 0;
    for (unsigned i = 0; i < n; i++) s += i;
    return s;
}
int main(void) {
    volatile unsigned n = 1000;
    return sum(n) == 499500 && sum(0) == 0 && sum(1) == 0 ? 0 : 1;
}
