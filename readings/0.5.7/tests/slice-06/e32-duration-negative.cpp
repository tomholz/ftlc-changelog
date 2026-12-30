#include <chrono>
int main() { std::chrono::duration<int, std::ratio<-1, 2>> d(1); (void)d; }
