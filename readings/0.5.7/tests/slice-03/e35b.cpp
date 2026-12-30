#include <cstdio>
#include <string>
struct Node { std::string s; Node* next = nullptr; };
int main() {
    Node a, b;
    a.s = "abc"; b.s = "xyz"; a.next = &b;
    Node* p = &a;
    p->s.insert((p = p->next, 1), "!");
    p = &a;
    p->s.push_back((p = p->next, '?'));
    p = &a;
    int at = int(p->s.find((p = p->next, 'b')));
    std::printf("%s %s %d\n", a.s.c_str(), b.s.c_str(), at);
}
