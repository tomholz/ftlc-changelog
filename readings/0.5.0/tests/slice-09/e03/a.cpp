// Two functions that the training run calls (hot1, hot2) and four that it does not (cold1 to cold4).
#define NI __attribute__((noinline))
volatile int sink;
NI void cold1(int x) { sink = x * 3; }
NI void cold2(int x) { sink = x * 5 + sink; sink = 1; }
NI void cold3(int x) { sink = x / 7 - sink * x; sink = 2; }
NI void cold4(int x) { sink = x ^ 1234567; }
NI void hot1(int x) { sink = sink + x * 11; }
NI void hot2(int x) { sink = sink - x * 13; }
int main(int argc, char**) {
    for (int k = 0; k < 1000; ++k) hot1(k), hot2(k);
    if (argc > 5) cold1(argc), cold2(argc), cold3(argc), cold4(argc);
}
