#include <stdio.h>
#include <elf.h>
int main(void) { printf("%d %d %d %d\n", NT_PRSTATUS, NT_GNU_BUILD_ID, NT_FILE, NT_X86_XSTATE); return 0; }
