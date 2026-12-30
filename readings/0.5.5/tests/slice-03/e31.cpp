#include <cstdio>
#include <stdexcept>
void again() { throw; }
int main() {
    try {
        try { throw std::runtime_error("one"); }
        catch (std::exception&) {
            try { throw 5; } catch (int) {}
            again();
        }
    } catch (std::runtime_error& e) { std::puts(e.what()); }
    try {
        try { throw 1; } catch (...) { try { again(); } catch (int i) { std::printf("in %d\n", i); } throw; }
    } catch (int i) { std::printf("out %d\n", i); }
}
