#include <cstdio>
#include <vector>
struct Node;
using It = std::vector<Node>::iterator;
struct Node { int v; std::vector<Node> kids; std::vector<Node>::iterator it; std::vector<Node>::const_iterator cit; };
int main() { Node n{1, {}, {}, {}}; n.kids.push_back(Node{7, {}, {}, {}}); std::vector<Node>::reverse_iterator r = n.kids.rbegin(); std::printf("%d\n", r->v); }
