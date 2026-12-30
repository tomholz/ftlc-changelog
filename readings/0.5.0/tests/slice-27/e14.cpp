// Containers of the class that is being defined, and a container whose instance is only named.
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
struct Node {
    std::map<std::string, Node> a;
    std::unordered_map<int, Node> b;
    std::set<Node*> c;
    using iter = std::map<std::string, Node>::iterator;
    int n = 1;
};
int main() { Node x; x.a["k"].n = 5; x.b[3].n = 6; std::printf("%d %d %d\n", x.a["k"].n, x.b[3].n, int(x.c.size())); }
