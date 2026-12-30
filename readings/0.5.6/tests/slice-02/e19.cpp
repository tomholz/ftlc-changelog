#include <string>
#include <vector>
#include <type_traits>
#include <cstdio>
int main() {
    std::string s; std::vector<int> v;
    std::printf("%d %d %d %d\n", int(std::is_pointer_v<std::string::iterator>), int(std::is_pointer_v<decltype(s.begin())>),
        int(std::is_pointer_v<std::vector<int>::iterator>), int(std::is_pointer_v<decltype(v.begin())>));
}
