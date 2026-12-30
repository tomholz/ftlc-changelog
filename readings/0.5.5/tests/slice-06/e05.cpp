// "throw;" in a destructor that runs while a second exception unwinds: the handled exception is the first one.
#include <cstdio>
struct D {
    ~D() {
        try { throw; }
        catch (int i) { std::printf("int %d\n", i); }
        catch (double d) { std::printf("double %.1f\n", d); }
    }
};
int main() {
    try { throw 1; }
    catch (int) {
        try { D d; throw 2.5; }
        catch (double x) { std::printf("outer double %.1f\n", x); }
    }
}
