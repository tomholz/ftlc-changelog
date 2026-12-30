typedef float f4 __attribute__((ext_vector_type(4)));
int main() { f4 v = {1, 2, 3, 4}; return sizeof v == 16 && v[1] == 2 ? 0 : 1; }
