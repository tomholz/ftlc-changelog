int main(void) {
  unsigned s = 0;
  __asm__("fnstsw %%ecx" : "=c"(s));
  return 0;
}
