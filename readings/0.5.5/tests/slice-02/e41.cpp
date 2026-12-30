#include <cstdio>
#include <string>
int main() { std::string a = "hello", s = "x"; s += {a.begin(), a.begin() + 3}; s += {a.data() + 3, 2ul}; s += {'!', '?'}; printf("%s\n", s.c_str()); }
