#include <cstdio>
#include <vector>
#include <string>
namespace N { struct P { int v = 6; }; }
int main() { N::P(x)[3]; std::vector<int>(y)[2]; std::string(z)[2] = {"a", "b"}; y[1].push_back(4); printf("%d %d %s\n", x[2].v, y[1][0], z[1].c_str()); }
