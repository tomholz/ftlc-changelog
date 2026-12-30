int main(void) { int n = 0; for (static_assert(1, "x"); n < 3; ++n) {} return n - 3; }
