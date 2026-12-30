int main(void) { int a[4]; char* c = (char*)&a[2]; int* i = a; return (int)(c - i) * 0; }
