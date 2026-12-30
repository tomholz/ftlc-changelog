// A string iterator given where a pointer is wanted.
#include <string>
int main() {
  std::string s = "abc";
  char* p = s.begin();
  return *p != 'a';
}
