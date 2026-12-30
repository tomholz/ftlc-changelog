// A static reference to std::string bound to an object that converts to it.
#include <cstdio>
#include <string>
const char* p = "text";
const std::string& at_namespace = p;
int main() {
    static const std::string& local = p;
    std::printf("%s %s\n", at_namespace.c_str(), local.c_str());
}
