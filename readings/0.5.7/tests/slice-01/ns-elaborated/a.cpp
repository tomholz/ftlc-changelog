#include "s.h"
int fb(); int main() { S s{1}; return s.a + fb() == 5 ? 0 : 1; }
