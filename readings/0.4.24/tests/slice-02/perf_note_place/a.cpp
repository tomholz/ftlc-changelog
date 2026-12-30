int caller(const int* a, int n);
// Each mixK is defined after the declaration of caller and before its definition.
int mix14(int x) {
    x ^= (x >> 2) + 1;
    x ^= (x >> 3) + 2;
    x ^= (x >> 4) + 3;
    x ^= (x >> 5) + 4;
    x ^= (x >> 6) + 5;
    x ^= (x >> 7) + 6;
    x ^= (x >> 8) + 7;
    x ^= (x >> 9) + 8;
    x ^= (x >> 10) + 9;
    x ^= (x >> 11) + 10;
    x ^= (x >> 12) + 11;
    x ^= (x >> 13) + 12;
    x ^= (x >> 1) + 13;
    x ^= (x >> 2) + 14;
    return x;
}
int mix20(int x) {
    x ^= (x >> 2) + 1;
    x ^= (x >> 3) + 2;
    x ^= (x >> 4) + 3;
    x ^= (x >> 5) + 4;
    x ^= (x >> 6) + 5;
    x ^= (x >> 7) + 6;
    x ^= (x >> 8) + 7;
    x ^= (x >> 9) + 8;
    x ^= (x >> 10) + 9;
    x ^= (x >> 11) + 10;
    x ^= (x >> 12) + 11;
    x ^= (x >> 13) + 12;
    x ^= (x >> 1) + 13;
    x ^= (x >> 2) + 14;
    x ^= (x >> 3) + 15;
    x ^= (x >> 4) + 16;
    x ^= (x >> 5) + 17;
    x ^= (x >> 6) + 18;
    x ^= (x >> 7) + 19;
    x ^= (x >> 8) + 20;
    return x;
}
int mix26(int x) {
    x ^= (x >> 2) + 1;
    x ^= (x >> 3) + 2;
    x ^= (x >> 4) + 3;
    x ^= (x >> 5) + 4;
    x ^= (x >> 6) + 5;
    x ^= (x >> 7) + 6;
    x ^= (x >> 8) + 7;
    x ^= (x >> 9) + 8;
    x ^= (x >> 10) + 9;
    x ^= (x >> 11) + 10;
    x ^= (x >> 12) + 11;
    x ^= (x >> 13) + 12;
    x ^= (x >> 1) + 13;
    x ^= (x >> 2) + 14;
    x ^= (x >> 3) + 15;
    x ^= (x >> 4) + 16;
    x ^= (x >> 5) + 17;
    x ^= (x >> 6) + 18;
    x ^= (x >> 7) + 19;
    x ^= (x >> 8) + 20;
    x ^= (x >> 9) + 21;
    x ^= (x >> 10) + 22;
    x ^= (x >> 11) + 23;
    x ^= (x >> 12) + 24;
    x ^= (x >> 13) + 25;
    x ^= (x >> 1) + 26;
    return x;
}
int mix32(int x) {
    x ^= (x >> 2) + 1;
    x ^= (x >> 3) + 2;
    x ^= (x >> 4) + 3;
    x ^= (x >> 5) + 4;
    x ^= (x >> 6) + 5;
    x ^= (x >> 7) + 6;
    x ^= (x >> 8) + 7;
    x ^= (x >> 9) + 8;
    x ^= (x >> 10) + 9;
    x ^= (x >> 11) + 10;
    x ^= (x >> 12) + 11;
    x ^= (x >> 13) + 12;
    x ^= (x >> 1) + 13;
    x ^= (x >> 2) + 14;
    x ^= (x >> 3) + 15;
    x ^= (x >> 4) + 16;
    x ^= (x >> 5) + 17;
    x ^= (x >> 6) + 18;
    x ^= (x >> 7) + 19;
    x ^= (x >> 8) + 20;
    x ^= (x >> 9) + 21;
    x ^= (x >> 10) + 22;
    x ^= (x >> 11) + 23;
    x ^= (x >> 12) + 24;
    x ^= (x >> 13) + 25;
    x ^= (x >> 1) + 26;
    x ^= (x >> 2) + 27;
    x ^= (x >> 3) + 28;
    x ^= (x >> 4) + 29;
    x ^= (x >> 5) + 30;
    x ^= (x >> 6) + 31;
    x ^= (x >> 7) + 32;
    return x;
}
int caller(const int* a, int n) {
    int s = n;
    for (int i = 0; i < n; ++i) {
        s += mix14(a[i] + 1 * s);
        s += mix14(a[i] + 2 * s);
        s += mix14(a[i] + 3 * s);
        s += mix14(a[i] + 4 * s);
        s += mix14(a[i] + 5 * s);
        s += mix14(a[i] + 6 * s);
        s += mix14(a[i] + 7 * s);
        s += mix20(a[i] + 1 * s);
        s += mix20(a[i] + 2 * s);
        s += mix20(a[i] + 3 * s);
        s += mix20(a[i] + 4 * s);
        s += mix20(a[i] + 5 * s);
        s += mix20(a[i] + 6 * s);
        s += mix20(a[i] + 7 * s);
        s += mix26(a[i] + 1 * s);
        s += mix26(a[i] + 2 * s);
        s += mix26(a[i] + 3 * s);
        s += mix26(a[i] + 4 * s);
        s += mix26(a[i] + 5 * s);
        s += mix26(a[i] + 6 * s);
        s += mix26(a[i] + 7 * s);
        s += mix32(a[i] + 1 * s);
        s += mix32(a[i] + 2 * s);
        s += mix32(a[i] + 3 * s);
        s += mix32(a[i] + 4 * s);
        s += mix32(a[i] + 5 * s);
        s += mix32(a[i] + 6 * s);
        s += mix32(a[i] + 7 * s);
    }
    return s;
}
int main(int argc, char**) { int a[2] = {argc, 2}; return caller(a, 2) == 12345; }
