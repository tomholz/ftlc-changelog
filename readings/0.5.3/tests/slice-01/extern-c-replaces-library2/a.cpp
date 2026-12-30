#include <cstddef>
extern "C" int atoi(char* s) { return 77; }
extern "C" long labs(long v) { return 78; }
extern "C" int other(void);
int main() { return other(); }
