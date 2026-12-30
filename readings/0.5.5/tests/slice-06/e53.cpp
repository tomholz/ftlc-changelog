// An unqualified min call with two objects of a std::chrono class: std is not an associated namespace.
#include <algorithm>
#include <chrono>
int main() {
    std::chrono::day d(3), e(4);
    return (unsigned)min(d, e) == 3 ? 0 : 1;
}
