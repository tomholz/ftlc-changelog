typedef float f4 __attribute__((ext_vector_type(4)));
int main() { f4 v = 1; return v == 1 ? 0 : 1; }
