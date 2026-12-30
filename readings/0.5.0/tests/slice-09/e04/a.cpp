int f0(int), f1(int), f2(int), f3(int), f4(int), f5(int), f6(int), f7(int);
int run(int op, int x) {
    switch (op) {
        case 0: return f0(x);
        case 1: return f1(x) + 1;
        case 2: return f2(x) + 2;
        case 3: return f3(x) + 3;
        case 4: return f4(x) + 4;
        [[likely]] case 5: return f5(x) + 5;
        case 6: return f6(x) + 6;
        case 7: return f7(x) + 7;
    }
    return 0;
}
