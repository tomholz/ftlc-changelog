#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char** argv) {
  if (argc > 1 && !strcmp(argv[1], "_exit")) _exit(0);
  if (argc > 1 && !strcmp(argv[1], "quick")) quick_exit(0);
  if (argc > 1 && !strcmp(argv[1], "exec")) {
    char* args[] = {(char*)"true", 0};
    char* env[] = {0};
    execve("/bin/true", args, env);
  }
  return 0;
}
