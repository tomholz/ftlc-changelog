// A static object of a class type in a header that two source files include.
#include "h.h"
int other();
int main() { std::printf("main %d ", obj.id != other()); }
