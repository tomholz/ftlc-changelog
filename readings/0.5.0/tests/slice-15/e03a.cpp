#include <stdio.h>
int stdé = 7;
int main() {
    int stdé = 1;
    printf("%d\n", ::stdé + stdé - 1);
    return 0;
}
