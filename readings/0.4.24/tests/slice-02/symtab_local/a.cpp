static int helper(int x) { return x * 3 + 1; }
namespace { __attribute__((noinline)) int inner(int x) { return helper(x) ^ 5; } }
__attribute__((noinline)) int visible(int x) { return inner(x) + 2; }
int main(int argc, char**) { return visible(argc) == 0; }
