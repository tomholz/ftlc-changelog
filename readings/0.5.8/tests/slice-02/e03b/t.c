#include <dlfcn.h>
#include <signal.h>
#include <stdio.h>
#if defined(USE_PLAIN) || !defined(__has_builtin)
#define CB(f) (f)
#elif __has_builtin(__builtin_ftl_callback) || defined(__FTLC__) || defined(__ftlc__)
#define CB(f) __builtin_ftl_callback(f)
#else
#define CB(f) (f)
#endif
typedef int (*action_t)(int, const struct sigaction *, struct sigaction *);
static volatile int seen;
static void handler(int s) { seen = s; }
int main(void) {
  void *h = dlopen("libc.so.6", RTLD_NOW);
  if (!h) { puts("not loaded"); return 1; }
  action_t action = (action_t)dlsym(h, "sigaction");
  struct sigaction a = {0};
  a.sa_handler = CB(handler);
  if (action(SIGUSR1, &a, 0)) return 2;
  raise(SIGUSR1);
  printf("handler ran: %d\n", seen == SIGUSR1);
  return 0;
}
