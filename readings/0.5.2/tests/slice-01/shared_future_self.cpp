#include <cstdio>
#include <future>
int main() {
    std::promise<int> p; std::shared_future<int> f = p.get_future().share();
    p.set_value(6);
    auto& r = f; f = r;
    std::printf("%d\n", (int)f.valid());
    if (f.valid()) std::printf("%d\n", f.get());
}
