#include <string>
enum class E { a = 1 };
int main() {
  std::string s = "hello";
#if N == 1
  s += E::a;
#elif N == 2
  s.push_back(E::a);
#elif N == 3
  (void)s.at(E::a);
#elif N == 4
  s.resize(E::a);
#elif N == 5
  (void)s.compare(E::a);
#elif N == 6
  s.swap("abc");
#elif N == 7
  s.erase(s.begin(), 2);
#elif N == 8
  s.resize('a', 3, 4);
#elif N == 9
  s += 'a';
#endif
}
