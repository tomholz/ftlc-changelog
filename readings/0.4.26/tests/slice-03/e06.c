#include <linux/perf_event.h>
#include <stdio.h>
#include <string.h>
int main(void) {
  struct perf_event_attr a;
  memset(&a, 0, sizeof a);
  a.size = sizeof a;
  a.disabled = 1;
  a.exclude_kernel = 1;
  a.sample_period = 1000;
  printf("%d\n", a.sample_freq == 1000 && a.size >= 128);
  return 0;
}
