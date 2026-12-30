int main(void) {
  long i = 0, v;
  __asm__("leaq 0(%%rip,%1,4), %0" : "=r"(v) : "r"(i));
  return v == 0;
}
