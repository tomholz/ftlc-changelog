#pragma once
#include <cstdio>
struct D { int k = 0; ~D() { std::printf("end %d\n", k); } };
static D d;
