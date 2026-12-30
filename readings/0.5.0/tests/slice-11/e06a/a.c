void a(int), b(int), c(int), d(int);
void pick(int k, int v) {
    switch (k) {
    case 0: a(v); a(1); break;
    case 1: b(v + 1); a(2); break;
    case 2: c(v * 3); b(4); break;
    case 3: d(v - 9); c(5); break;
    case 4: a(v ^ 5); d(6); break;
    case 5: b(v | 1); b(7); break;
    case 6: c(v & 6); c(8); break;
    case 7: d(v / 7); a(9); break;
    }
}
