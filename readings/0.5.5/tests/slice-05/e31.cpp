constexpr int g() {
    int r = 0;
    for (int i = 0; i < 2; ++i)
        switch (i) {
            case 0: int b[100]; b[4] = 7; break;
            case 1: r = b[4];
        }
    return r;
}
constexpr int bad = g();
int main() { return bad; }
