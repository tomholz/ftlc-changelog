#include <cstdio>
#include <ranges>
#include <string>
int main() {
  for (std::string s : {"", ",", "a,b", "a,b,", ",,x"}) {
    int n = 0; for (auto p : s | std::views::split(',')) { printf("[%.*s]", (int)std::ranges::distance(p), &*p.begin()); n++; }
    printf("%d ", n);
  }
  puts("");
}
