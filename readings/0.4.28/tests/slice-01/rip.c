int table[4] = {1, 2, 3, 4};
int main(void) {
  long i = 2;
  int v;
  __asm__("movl table(%%rip,%1,4), %0" : "=r"(v) : "r"(i));
  return v;
}
