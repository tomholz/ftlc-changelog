int run(const unsigned char *s, int n) {
    int state = 0, acc = 0;
    for (int i = 0; i < n; i++) {
        switch (state) {
            case 0: acc += s[i]; state = 1; break;
            case 1: acc ^= 5; state = 2; break;
            case 2: acc *= 3; state = 3; break;
            case 3: acc -= s[i]; state = 4; break;
            case 4: acc += 7; state = 0; break;
        }
    }
    return acc;
}
