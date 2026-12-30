volatile int v;
int f(int k) {
    switch (k) {
        [[unlikely]] case 10: v = 111; v = 112; return 4;
        case 200: v = 222; v = 223; return 5;
        case 3000: v = 333; v = 334; return 6;
    }
    return 7;
}
