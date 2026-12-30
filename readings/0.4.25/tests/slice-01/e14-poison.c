#pragma GCC poison strcpy_old
int strcpy_old(void) { return 0; }
int main(void) { return strcpy_old(); }
