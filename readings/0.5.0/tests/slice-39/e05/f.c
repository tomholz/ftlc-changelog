int pick(int k) {
    switch (k) {
        case 0: return 12;
        case 1: return 5;
        case 2: return 81;
        case 3: return 44;
        default:
            if (k < 0) return 7;
            return 99;
    }
}
