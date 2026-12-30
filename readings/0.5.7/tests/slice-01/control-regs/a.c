unsigned long rd0(void) { unsigned long v; __asm__ volatile("mov %%cr0, %0" : "=r"(v)); return v; }
void wr3(unsigned long v) { __asm__ volatile("mov %0, %%cr3" : : "r"(v)); }
unsigned long rd7(void) { unsigned long v; __asm__ volatile("mov %%db7, %0" : "=r"(v)); return v; }
