#include <cstdio>
struct Node { const Node* next; int v; };
constexpr Node a{nullptr, 1};
constexpr Node b{&a, 2};
constexpr Node c{&b, 3};
constexpr const char* names[] = {"x", "yy"};
constexpr int sum(const Node* n) { int s = 0; for (; n; n = n->next) s += n->v; return s; }
constexpr int len(const char* p) { int n = 0; while (*p++) ++n; return n; }
struct Self { const Self* me; int k; };
extern const Self self;
constexpr Self self{&self, 9};
int main() {
    constexpr int s = sum(&c), l = len(names[1]), k = self.me->k;
    constexpr bool same = &b == c.next, m = self.me == &self;
    std::printf("%d %d %d %d %d\n", s, l, k, same, m);
}
