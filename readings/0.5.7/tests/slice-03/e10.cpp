#include <cstdio>
#include <type_traits>
class K {
    static int hid() { return 1; }
public:
    int v = hid();
};
struct Host { class In { static int hid() { return 2; } public: int a = 0; int v = hid(); }; };
int main() { std::printf("%d %d %d\n", std::is_default_constructible_v<K>, __is_constructible(Host::In, int), requires { Host::In{1}; }); }
