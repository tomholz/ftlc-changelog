// A quantity literal of the si plugin and the types it declares.
#include <cstdio>
constexpr si::Velocity v = si`36 km/h`;
int main() {
    double hours = 2;
    si::Length way = v * si`${hours} h`;
    std::printf("%.1f %.1f\n", v.in(si`m/s`), way.in(si`km`));
}
