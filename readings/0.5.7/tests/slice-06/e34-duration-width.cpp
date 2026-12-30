#include <chrono>
#include <iomanip>
#include <iostream>
struct R {
  int v = 0;
  R() = default;
  R(int v) : v(v) {}
  R operator+() const { return *this; }
  friend std::ostream& operator<<(std::ostream& o, const R& r) { return o << '<' << r.v << '>'; }
};
int main() {
  std::cout << '[' << std::setw(8) << std::chrono::duration<R>(R(5)) << "]\n";
}
