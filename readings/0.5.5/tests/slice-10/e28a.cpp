#include <iostream>
#include <string>
int main() {
  const int n = 4000000;
  std::u16string s(n, u'a');
  s[n - 1] = u'z';
  s.shrink_to_fit();
  s.append(s.data() + 1, n - 1);
  std::cout << "size " << s.size() << " own characters appended " << (s[n] == u'a' && s.back() == u'z') << std::endl;
}
