#include <string>
#include <cstdio>
int main() { const std::string s = "a"; s.operator+=("bb"); std::puts(s.c_str()); }
