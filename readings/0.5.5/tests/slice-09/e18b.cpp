#include <format>
#include <iostream>
#include <string>
using namespace std;
template <class F, class... A> void print(const F& f, const A&...) { cout << "own " << f << '\n'; }
int main() {
  string s = "hello";
  print(s, 1);
}
