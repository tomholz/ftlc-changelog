#include <cstdio>
struct D {
    int v;
    ~D() { std::printf("~%d ", v); }
};
int main() {
    for (const auto& d : {D{1}, D{2}}) std::printf("[%d] ", d.v);
    std::puts("end");
}
