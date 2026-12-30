#include <cstdio>
#include <cstring>
#include <grp.h>
int main() {
  char line[4096], user[256] = "";
  FILE* f = std::fopen("/etc/group", "r");
  while (!*user && std::fgets(line, sizeof line, f)) {
    char* m = std::strrchr(line, ':') + 1;
    std::sscanf(m, "%255[^,\n]", user);
  }
  std::printf("member found: %d\n", *user != 0);
  std::fflush(stdout);
  initgroups(user, 12345);
}
