#include <cstdio>
#include <map>
#include <string>
#include <vector>
int main(int argc, char **) {
    std::vector<std::string> v; std::map<std::string, int> m;
    for (int i = 0; i < argc + 5; ++i) v.push_back(std::to_string(i)), m[v.back()] = i;
    std::printf("%d\n", int(m.size()));
}
