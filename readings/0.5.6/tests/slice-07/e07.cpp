// The year -1 read by chrono::parse.
#include <chrono>
#include <cstdio>
#include <sstream>
int main() {
  using namespace std::chrono;
  std::istringstream a("-0001-02-03"), b("-0001"), c("-0001-05");
  year_month_day d{};
  year y{};
  year_month m{};
  bool ra = !(a >> parse("%5Y-%m-%d", d)).fail();
  bool rb = !(b >> parse("%5Y", y)).fail();
  bool rc = !(c >> parse("%5Y-%m", m)).fail();
  std::printf("%d %d %d %d %d %d\n", ra, (int)d.year(), rb, (int)y, rc, (int)m.year());
}
