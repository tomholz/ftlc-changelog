#include <locale.h>
#include <stdio.h>
int main(void) {
  const char* names[] = {"C.UTF-8", "C.utf8", "C.UTF8", "C.utf-8"};
  for (int i = 0; i < 4; i++) {
    const char* s = setlocale(LC_ALL, names[i]);
    int n = newlocale(LC_ALL_MASK, names[i], (locale_t)0) != (locale_t)0;
    printf("%s setlocale=%d newlocale=%d\n", names[i], s != NULL, n);
  }
}
