double factor(unsigned k, double other) {
    double r;
    switch (k) {
        case 10: r = 0.5; break;
        case 11: r = 2.25; break;
        case 12: r = 7.0; break;
        case 13: r = -3.5; break;
        case 14: r = 11.0; break;
        default: r = other; break;
    }
    return r;
}
