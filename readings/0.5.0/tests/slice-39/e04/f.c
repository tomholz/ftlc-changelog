void tally(const unsigned char *s, int n, int *out) {
    int words = 0, marks = 0, lines = 3;
    for (int i = 0; i < n; ++i) {
        switch (s[i]) {
            case ' ': words += 1; break;
            case '\t': words += 4; break;
            case '.': marks += 2; break;
            case ',': marks += 1; break;
            case '\n': lines += 1; words += 1; break;
            default: break;
        }
    }
    out[0] = words;
    out[1] = marks;
    out[2] = lines;
}
