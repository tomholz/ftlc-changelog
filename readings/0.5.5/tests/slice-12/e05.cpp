#include <array>
#include <cstdio>
#include <optional>
#include <span>
#include <string_view>
#include <vector>
#include <csetjmp>
#include <csignal>
static sigjmp_buf back;
static void on_abort(int) { siglongjmp(back, 1); }
template <class F> void probe(const char* what, F f) {
  std::signal(SIGABRT, on_abort);
  if (sigsetjmp(back, 1)) std::printf("%s: stopped\n", what);
  else { f(); std::printf("%s: went on\n", what); }
  std::fflush(stdout);
}
volatile int sink;
volatile unsigned long two = 2;
int main() {
  static int store[8] = {};
  std::vector<int> v(8); v.resize(2);
  std::array<int, 2>* a = reinterpret_cast<std::array<int, 2>*>(store);
  std::span<int> s(store, 2);
  std::string_view sv("abcd", 2);
  std::optional<int> o;
  probe("vector", [&] { sink = v[two]; });
  probe("array", [&] { sink = (*a)[two]; });
  probe("span", [&] { sink = s[two]; });
  probe("string_view", [&] { sink = sv[two]; });
  probe("optional", [&] { sink = *o; });
}
