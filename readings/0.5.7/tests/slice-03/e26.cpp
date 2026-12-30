#include <cstdio>
struct R { const R* r; int v; const int* p; };
extern const R r;
struct Ring { Ring* next; int n; };
extern Ring ring[2];
struct Node { Node* prev; Node* next; constexpr Node() : prev(this), next(this) {} };
extern Node head;
int early() { return (r.r == &r) + 2 * (r.p == &r.v) + 4 * (ring[0].next == &ring[1]) + 8 * (head.next == &head); }
int first = early();
const R r{&r, 3, &r.v};
Ring ring[2] = {{&ring[1], 1}, {&ring[0], 2}};
Node head;
int main() { std::printf("%d\n", first); }
