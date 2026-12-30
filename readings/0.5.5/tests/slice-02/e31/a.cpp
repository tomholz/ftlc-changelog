#include "h.h"
thread_local int S::a = 0;
int main() { return S::a; }
