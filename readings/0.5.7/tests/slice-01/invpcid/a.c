struct desc { unsigned long pcid, addr; };
void inv(struct desc *d, unsigned long type) { __asm__ volatile("invpcid %0, %1" : : "m"(*d), "r"(type) : "memory"); }
