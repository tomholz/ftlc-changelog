#include <cstdio>
void again() { try { throw 'c'; } catch (char) {} throw; }
int deep(int n) { try { if (n) return deep(n - 1); throw 2.5; } catch (double) { try { throw n; } catch (int) {} return 1; } }
int main() {
    try {
        try { throw 42; }
        catch (int) { deep(3); again(); }
    } catch (char) { std::puts("char"); } catch (double) { std::puts("double"); } catch (int i) { std::printf("%d\n", i); }
}
