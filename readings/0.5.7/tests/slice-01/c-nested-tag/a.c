#include "n.h"
int fb(void); int fc(void); int main(void) { struct I i = {1}; return i.v + fb() + fc() == 6 ? 0 : 1; }
