typedef float f4 __attribute__((ext_vector_type(4)));
int main() { return sizeof(f4) == 16 ? 0 : 1; }
