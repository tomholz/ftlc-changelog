#include <string>
std::string f() { return ::std::string("x"); }
int main() { return f() == ":: std::" ? 1 : 0; }
