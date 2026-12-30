#include <errno.h>
#include <locale.h>
#include <stdio.h>
int main(void) {
  const char* names[] = {"C", "POSIX", "C.UTF-8", "C.nonsense", "C.ISO-8859-1"};
  for (int i = 0; i < 5; i++) {
    int s = setlocale(LC_ALL, names[i]) != NULL;
    errno = 0;
    int n = newlocale(LC_ALL_MASK, names[i], (locale_t)0) != (locale_t)0;
    printf("%s setlocale=%d newlocale=%d enoent=%d\n", names[i], s, n, errno == ENOENT);
  }
}
