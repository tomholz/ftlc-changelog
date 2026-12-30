int run_length(int kind, int *extra) {
    int r, x;
    switch (kind) {
        case 0: r = 5; x = 11; break;
        case 1: r = 9; x = 3; break;
        case 2: r = 2; x = 40; break;
        case 3: r = 31; x = 8; break;
        case 4: r = 14; x = 27; break;
        case 5: r = 6; x = 1; break;
        case 6: r = 80; x = 19; break;
        default: r = 1; x = 0; break;
    }
    *extra = x;
    return r;
}
