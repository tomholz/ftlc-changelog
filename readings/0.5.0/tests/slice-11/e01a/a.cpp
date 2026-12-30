#include <cstdio>
int value = 7;
int* pointer = &value;
int main() { std::printf("%p %d\n", (void*)&value, *pointer); }
