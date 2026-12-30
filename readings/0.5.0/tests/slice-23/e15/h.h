#include <cstdio>
#include <string>
struct O {
    std::string s; int id;
    static inline int count = 0;
    O() : s("a string that is long enough to be allocated"), id(++count) { std::printf("+%d ", id); }
    ~O() { std::printf("-%d ", id); }
};
static O obj;
