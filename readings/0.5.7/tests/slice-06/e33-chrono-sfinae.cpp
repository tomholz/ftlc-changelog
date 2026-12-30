#include <chrono>
#include <cstdio>
using namespace std::chrono;
template <class D> concept Abs = requires(D d) { std::chrono::abs(d); };
template <class T> concept Cast = requires(seconds s) { duration_cast<T>(s); };
template <class T> concept Floor = requires(sys_seconds s) { floor<T>(s); };
int main() {
  std::printf("%d %d  %d %d  %d %d\n", Abs<seconds>, Abs<duration<unsigned>>, Cast<minutes>, Cast<int>, Floor<minutes>, Floor<int>);
}
