#include <initializer_list>
int main() {
    long sum = 0;
    for (long x : {1, 2L}) sum += x;
    return (int)sum;
}
