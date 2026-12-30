// nearly all of the training run's time is spent in calls of strrchr with short strings
#include <cstdio>
#include <cstring>
__attribute__((noinline)) long drive(const char *const *names, int n) {
    long s = 0;
    for (int i = 0; i < n; ++i) {
        const char *p = strrchr(names[i & 3], '/');
        s += p ? p - names[i & 3] : -1;
    }
    return s;
}
int main(int argc, char **) {
    char a[4][24];
    const char *names[4];
    for (int i = 0; i < 4; ++i) {
        snprintf(a[i], sizeof a[i], "d%d/e%d/f%d", i, argc * 10, i);
        names[i] = a[i];
    }
    fprintf(stderr, "%ld\n", drive(names, 3000000));
}
