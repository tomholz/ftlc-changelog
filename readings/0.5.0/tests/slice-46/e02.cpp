#include <cstdio>
#include <cstdint>
static int value = 7;
static int twice(int x) { return 2 * x; }
static const char* const names[] = {"one", "two"};
static int (*const table[])(int) = {twice};
#pragma pack(push, 1)
struct Packed { char c; int* p; };
#pragma pack(pop)
static Packed packed = {'x', &value};
static thread_local int* local = &value;
int main() {
  unsigned char h[20] = {};
  std::FILE* f = std::fopen("/proc/self/exe", "rb");
  if (!f || std::fread(h, 1, 20, f) != 20) return 2;
  std::fclose(f);
  std::printf("type %d\n", h[16]);
  std::printf("above 4 GiB: %d\n", reinterpret_cast<std::uintptr_t>(&value) >> 32 != 0);
  std::printf("%s %s %d %d %d\n", names[0], names[1], table[0](4), *packed.p, *local);
}
