#include <cstdio>
#include <string>
#include <vector>
struct Node { std::vector<int> v; std::string s; int arr[3]; Node* next = nullptr; };
int main() {
    Node a, b;
    a.v = {1, 2, 3}; b.v = {4, 5, 6}; a.s = "abc"; b.s = "xyz";
    a.next = &b;
    Node* p = &a;
    p->v.push_back((p = p->next, 7));
    std::printf("%zu %zu\n", a.v.size(), b.v.size());
    p = &a;
    p->s.append((p = p->next, "!"));
    std::printf("%s %s\n", a.s.c_str(), b.s.c_str());
    p = &a;
    int r = p->v[(p = p->next, 1)];
    p = &a;
    char c = p->s[(p = p->next, 1)];
    std::printf("%d %c\n", r, c);
}
