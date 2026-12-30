#include <string>
#include <vector>
#include <initializer_list>
#include <cstdio>
struct K0 { int v; };
int pick(const K0&) { return 0; }
struct K1 { int v; };
int pick(const K1&) { return 1; }
struct K2 { int v; };
int pick(const K2&) { return 2; }
struct K3 { int v; };
int pick(const K3&) { return 3; }
struct K4 { int v; };
int pick(const K4&) { return 4; }
struct K5 { int v; };
int pick(const K5&) { return 5; }
struct K6 { int v; };
int pick(const K6&) { return 6; }
struct K7 { int v; };
int pick(const K7&) { return 7; }
struct K8 { int v; };
int pick(const K8&) { return 8; }
struct K9 { int v; };
int pick(const K9&) { return 9; }
struct K10 { int v; };
int pick(const K10&) { return 10; }
struct K11 { int v; };
int pick(const K11&) { return 11; }
struct K12 { int v; };
int pick(const K12&) { return 12; }
struct K13 { int v; };
int pick(const K13&) { return 13; }
struct K14 { int v; };
int pick(const K14&) { return 14; }
struct K15 { int v; };
int pick(const K15&) { return 15; }
struct K16 { int v; };
int pick(const K16&) { return 16; }
struct K17 { int v; };
int pick(const K17&) { return 17; }
struct K18 { int v; };
int pick(const K18&) { return 18; }
struct K19 { int v; };
int pick(const K19&) { return 19; }
int pick(const std::string& v) { return 100 + (int)v.size(); }
int main() {
    std::initializer_list<char> list = {'a', 'b'}; std::printf("%d\n", pick("abc"));
    std::printf("%d\n", pick(list));
    std::printf("%d\n", pick(K3{1}));
}
