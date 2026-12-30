#include <stdio.h>
int group(int);
int main(void) {
    for (int k = -1; k < 26; ++k) printf("%d ", group(k));
    printf("%d\n", group(65));
}
