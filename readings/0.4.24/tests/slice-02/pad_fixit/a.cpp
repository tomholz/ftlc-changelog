#include <string>
constexpr int base = 4;
struct Packet {
    char kind = char(base);
    double value = double(base) * 2;
    char tail = [] { return 'x'; }();
    int count = 0;
    char last = 'y';
};
int main() { Packet p; return p.kind - 4; }
