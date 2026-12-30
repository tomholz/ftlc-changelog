// A static reference to the std::string base of a class where that base is not the first one.
#include <cstdio>
#include <string>
struct First { long a = 1; };
struct X : First, std::string { X() : std::string("text") {} };
X x;
std::string& at_namespace = x;
int main() {
    static std::string& local = x;
    std::printf("%s %s %d\n", at_namespace.c_str(), local.c_str(), &local == static_cast<std::string*>(&x));
}
