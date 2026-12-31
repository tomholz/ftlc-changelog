#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
int main(void) {
  static const unsigned char code[] = {0xB8, 0x78, 0x56, 0x34, 0x12, 0xC3}; /* mov eax, 0x12345678; ret */
  void* m = mmap(0, 4096, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  memcpy(m, code, sizeof code);
  unsigned char (*b)(void) = (unsigned char (*)(void))m;
  short (*s)(void) = (short (*)(void))m;
  int x = b(), y = s();
  printf("%x %x\n", x, y);
}
