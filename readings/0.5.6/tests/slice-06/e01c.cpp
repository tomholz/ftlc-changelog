#include <cstdio>
#include <vector>
struct A { void f(int*) { std::puts("pointer"); } void f(std::vector<int>::iterator) { std::puts("iterator"); } };
int main() {
  std::vector<int> v{1, 2};
  A a;
  a.f(v.data());
  a.f(v.begin());
}
