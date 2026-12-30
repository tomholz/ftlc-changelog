int unusual(int k);
int code(int k) {
    switch (k) {
        case 0: return 310;
        case 1: return 25;
        case 2: return 777;
        case 3: return 102;
        case 5: return 640;
        case 6: return 11;
        default: return unusual(k);
    }
}
