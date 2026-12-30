extern "C" int printf(const char*, ...);
namespace n { extern "C" unsigned long strlen(const char*); extern "C" int toupper(int); extern "C" int atoi(const char*); }
extern "C" int tolower(int);
int main() {
    int (*p)(int) = &tolower;
    int (*q)(int) = &n::toupper;
    printf("%lu %c %c %d\n", n::strlen("abc"), p('Q'), q('a'), n::atoi("42"));
}
