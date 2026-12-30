#include <cstdio>
#include <functional>
struct Self {
    const void** out;
    void operator()() const { *out = this; }
};
int main() {
    const void* seen = nullptr;
    std::function<void()> f = Self{&seen};
    f();
    std::printf("same object: %d\n", seen == f.target<Self>());
}
