#include <cstdio>
#include <string>
#include <vector>
struct Err : std::string { using std::string::string; };
struct X { int pad = 1; };
struct Two : X, std::vector<int> {};
int main() {
    try { throw Err("text"); } catch (const std::string& s) { std::printf("string %s\n", s.c_str()); } catch (...) { std::puts("other"); }
    try { Two t; t.push_back(3); throw t; } catch (std::vector<int>& v) { std::printf("vector %d\n", (int)v.size()); } catch (...) { std::puts("other"); }
}
