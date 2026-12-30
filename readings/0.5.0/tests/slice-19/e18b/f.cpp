int f(int& __restrict a, int& __restrict b) { a = 1; b = 2; return a; }
int g(int* __restrict a = nullptr, int* __restrict b = nullptr) { *a = 1; *b = 2; return *a; }
