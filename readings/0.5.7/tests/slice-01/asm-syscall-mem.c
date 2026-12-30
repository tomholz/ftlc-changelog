struct buf { char c[4]; };
int main(void) {
    char t[4] = {'o', 'k', '\n', 0};
    long r[2] = {0, 0}; int i = 0;
    __asm__ volatile("syscall" : "=a"(r[i++]) : "a"(1), "D"(1), "S"(t), "d"(3), "m"(*(struct buf *)t) : "rcx", "r11");
    return r[0] == 3 && i == 1 ? 0 : 1;
}
