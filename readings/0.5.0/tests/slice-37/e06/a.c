/* The same two doubles are read again after stores to an object that cannot overlap them. */
double out[4];
void f(const double *restrict x, double *restrict r) {
    double a = x[0], b = x[1];
    r[0] = a * 3.0 + 1.0;
    r[1] = b * 3.0 + 1.0;
    double c = x[0], d = x[1];
    r[2] = c * a + 2.0;
    r[3] = d * b + 2.0;
}
static double s[2];
void g(double k) {
    double l[4];
    l[0] = s[0] * k, l[1] = s[1] * k;
    out[0] = l[0], out[1] = l[1];
    out[2] = s[0] * s[0] + l[0], out[3] = s[1] * s[1] + l[1];
    s[0] += 1, s[1] += 1;
}
