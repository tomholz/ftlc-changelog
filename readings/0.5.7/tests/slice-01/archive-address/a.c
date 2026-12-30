int f(void); int (*p)(void) = f; int main(void) { return p() - 7; }
