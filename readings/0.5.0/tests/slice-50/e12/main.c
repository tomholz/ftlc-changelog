volatile int v;
__attribute__((noinline)) void hit(void) { v = v + 1; }
int main(void) {
  for (int i = 0; i < 10000; i++) hit();
  return 0;
}
