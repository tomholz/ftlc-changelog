#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
static void bye(void) { puts("atexit of the program"); }
static void lib_bye(int code, void *arg) { printf("on_exit of the library: %d %d\n", code, *(int *)arg); }
typedef int (*on_exit_t)(void (*)(int, void *), void *);
static int seven = 7;
int main(void) {
  void *h = dlopen("libc.so.6", RTLD_NOW);
  if (!h) { puts("not loaded"); return 1; }
  on_exit_t reg = (on_exit_t)dlsym(h, "on_exit");
  atexit(bye);
  reg(lib_bye, &seven);
  int st = 0;
  fflush(stdout);
  if (fork() == 0) exit(3);
  wait(&st);
  printf("child: %d\n", WEXITSTATUS(st));
  exit(0);
}
