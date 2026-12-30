void on(void) { __asm__ volatile("stac"); }
void off(void) { __asm__ volatile("clac"); }
void back(void) { __asm__ volatile("sysretq"); }
int main(void) { return 0; }
