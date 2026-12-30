#include "box.h"
#include <cstdio>
int from_a();
int main() { std::printf("%d %d\n", from_a(), Box<char>().get()); }
