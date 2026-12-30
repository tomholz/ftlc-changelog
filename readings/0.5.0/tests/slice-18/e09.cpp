#include <cstdio>
#include <string>
int main() {
    auto* p = new std::string{'a', 'b', 'c'};
    std::printf("%s %zu\n", p->c_str(), p->size());
    delete p;
}
