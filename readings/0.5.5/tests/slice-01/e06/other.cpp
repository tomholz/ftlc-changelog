#include <cstdio>
struct Announce { Announce() { std::puts("unused member linked"); } } announce;
int not_used() { return 1; }
