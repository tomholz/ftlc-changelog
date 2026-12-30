#include <stdio.h>
#include <string.h>
/* The type field of the running program's own ELF header: 2 = fixed address, 3 = position independent. */
static int one(int x) { return x + 1; }
static int two(int x) { return x * 2; }
static int (*const table[2])(int) = {one, two};
static int numbers[8] = {3, 1, 4, 1, 5, 9, 2, 6};
static const char *name(int k) {
    switch (k) {
    case 0: return "zero"; case 1: return "one"; case 2: return "two"; case 3: return "three";
    case 4: return "four"; case 5: return "five"; case 6: return "six"; default: return "many";
    }
}
int main(int argc, char **argv) {
    unsigned char head[18];
    FILE *f = fopen("/proc/self/exe", "rb");
    if (!f || fread(head, 1, 18, f) != 18) return 1;
    fclose(f);
    (void)argv;
    int sum = 0;
    for (int i = 0; i < 8; i++) sum += table[(i + argc) & 1](numbers[i]);
    printf("type %d sum %d %s %s\n", head[16], sum, name(argc + 2), name(argc + 20));
    return 0;
}
