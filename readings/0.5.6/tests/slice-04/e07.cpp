#include <cstdio>
#include <string>
#include <vector>
struct J : std::vector<double> {
  using std::vector<double>::push_back;
  int own = 0;
  void push_back(int) { own = 1; }
};
struct D : std::string { using std::string::append; void append(const char*) = delete; };
template <class T> void f() { printf("%d\n", requires(T d) { d.append("a"); }); }
int main() {
  J j;
  j.push_back('a');
  printf("%d %d\n", j.own, (int)j.size());
  f<D>();
}
