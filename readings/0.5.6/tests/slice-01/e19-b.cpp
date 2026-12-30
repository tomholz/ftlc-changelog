#include <cstdio>
#include <string>
#include <string_view>
#include <vector>
int main() {
    std::string s, t; std::vector<int> v, w; std::string_view sv; const char* c = "a";
    std::printf("%d%d%d%d%d ", noexcept(s.shrink_to_fit()), noexcept(s.resize(3)), noexcept(s.find(t)), noexcept(s.find(c)), noexcept(s.rfind(sv)));
    std::printf("%d%d%d%d%d ", noexcept(s == t), noexcept(s == c), noexcept(s < t), noexcept(s.compare(t)), noexcept(s.compare(c)));
    std::printf("%d%d%d%d%d ", noexcept(s.starts_with('a')), noexcept(s.starts_with(c)), noexcept(s.contains(sv)), noexcept(s.clear()), noexcept(s.pop_back()));
    std::printf("%d%d%d%d%d ", noexcept(v.push_back(1)), noexcept(v.resize(0)), noexcept(v.clear()), noexcept(v.shrink_to_fit()), noexcept(v = w));
    std::printf("%d%d%d%d%d\n", noexcept(s.begin()), noexcept(v.rbegin()), noexcept(s.data()), noexcept(s.find_first_of(c)), noexcept(s.capacity()));
}
