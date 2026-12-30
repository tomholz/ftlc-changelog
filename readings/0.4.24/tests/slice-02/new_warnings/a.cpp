struct Pair { int first, second; };
Pair p{.second = 2, .first = 1};
struct Later;
void take(Later) {}
constexpr int pick(int x) { if (x > 0) return x; }
struct Text { Text(const char (&)[3]) {} };
int main() {
    constexpr int bad = pick(-1);
    for (Text t : {"ab", "cd"}) (void)t;
    return p.first - 1 + bad * 0;
}
