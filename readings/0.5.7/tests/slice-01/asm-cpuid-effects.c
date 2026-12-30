int main(void) {
    unsigned a[2] = {0, 0}, b, c, d; int i = 0, k = 0;
    __asm__ volatile("cpuid" : "=a"(a[i++]), "=b"(b), "=c"(c), "=d"(d) : "a"(0), "c"(0), "r"(k++));
    return i == 1 && k == 1 && a[0] ? 0 : 1;
}
