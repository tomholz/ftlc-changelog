int main(void) { int a[4]; unsigned* u = (unsigned*)&a[2]; int* i = a; return (int)(u - i) - 2; }
