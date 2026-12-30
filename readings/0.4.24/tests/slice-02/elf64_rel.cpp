#include <elf.h>
#include <cstdio>
int main() {
    Elf64_Rel r = {16, 7};
    std::printf("%d %d\n", int(sizeof r), int(r.r_offset + r.r_info));
}
