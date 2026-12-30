#include <csignal>
#include <cstdio>
#include <unistd.h>
void on(int s) { (void)!write(1, s == SIGSEGV ? "segv\n" : "other\n", s == SIGSEGV ? 5 : 6); _exit(3); }
int one(int v) { return v; }
int main(int argc, char**) {
    signal(SIGSEGV, on); signal(SIGILL, on); signal(SIGABRT, on); signal(SIGTRAP, on);
    int (*volatile f)(int) = argc > 5 ? one : nullptr;
    std::printf("%d\n", f(2));
}
