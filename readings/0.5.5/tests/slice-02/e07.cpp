#include <functional>
#include <cstdio>
template <class T> concept complete = requires { sizeof(T); };
int main() { printf("%d %d %d\n", complete<std::function<int>>, complete<std::function<int() const>>, complete<std::function<int()>>); }
