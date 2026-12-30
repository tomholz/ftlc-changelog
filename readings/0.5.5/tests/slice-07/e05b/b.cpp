#include "box.h"
#include <cstdio>
static int helper(int) { return 2; }
int from_a();
int main() { std::printf("%d %d %d %d\n", from_a(), Box<char>().get(), Box<char>().conv(1), helper(1)); }
