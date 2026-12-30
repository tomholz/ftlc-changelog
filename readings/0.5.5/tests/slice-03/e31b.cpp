#include <cstdio>
void again() { throw; }
struct G { ~G() { try { throw 'c'; } catch (char) {} } };
int main() {
    try {
        try { throw 1; }
        catch (int) {
            try { G g; throw 2.5; } catch (double) { std::puts("double"); }
            { G g; }
            try { throw; } catch (int i) { std::printf("int %d\n", i); }
            try { again(); } catch (double) { std::puts("wrong"); } catch (int i) { std::printf("int %d\n", i); }
            throw;
        }
    } catch (double) { std::puts("wrong"); } catch (int i) { std::printf("out %d\n", i); }
}
