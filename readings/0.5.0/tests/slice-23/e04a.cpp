// Static references to a library base class of the initializer.
#include <cstdio>
#include <ostream>
#include <sstream>
std::ostringstream buf;
std::ostream& at_namespace = buf;
struct S { static std::ostream& member; };
std::ostream& S::member = buf;
int main() {
    static std::ostream& local = buf;
    at_namespace << 1;
    S::member << 2;
    local << 3;
    std::printf("%s\n", buf.str().c_str());
}
