#include <cstdio>
#include <cstdlib>
#include <new>
#include <string>
std::size_t biggest;
void* operator new(std::size_t n) { if (n > biggest) biggest = n; return std::malloc(n); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
int main() {
  std::wstring s = L"12 " + std::wstring(5000, L'x');
  biggest = 0;
  std::size_t at = 0;
  int v = std::stoi(s, &at);
  std::printf("%d %d large allocation %d\n", v, (int)at, biggest > 1000);
}
