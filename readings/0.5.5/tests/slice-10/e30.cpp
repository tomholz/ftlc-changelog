#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a = 5;
  int x = a.fetch_max(9), y = a.fetch_min(2);
  std::cout << x << y << a.load() << "\n";
}
