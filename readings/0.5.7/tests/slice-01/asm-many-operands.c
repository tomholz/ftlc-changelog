int main(void) {
    long r = 0, a = 1, b = 2, c = 3, d = 4, e = 5, f = 6, g = 7, h = 8, i = 9, j = 10, k = 11, l = 12, m = 13, n = 14, o = 15;
    __asm__("add %1, %0\nadd %2, %0\nadd %3, %0\nadd %4, %0\nadd %5, %0\nadd %6, %0\nadd %7, %0\nadd %8, %0\n"
            "add %9, %0\nadd %10, %0\nadd %11, %0\nadd %12, %0\nadd %13, %0\nadd %14, %0\nadd %15, %0"
            : "+&r"(r) : "g"(a), "g"(b), "g"(c), "g"(d), "g"(e), "g"(f), "g"(g), "g"(h), "g"(i), "g"(j), "g"(k), "g"(l), "g"(m), "g"(n), "g"(o));
    return r == 120 ? 0 : 1;
}
