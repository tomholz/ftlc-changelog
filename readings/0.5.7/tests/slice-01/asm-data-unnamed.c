__asm__(".data\n.long 7\n.balign 16\nlab: .long 9\n.text\n");
extern int lab;
int main(void) { return (unsigned long)&lab % 16 == 0 && lab == 9 ? 0 : 1; }
