#pragma once
#include <functional>
using namespace std;
inline int add(int a, int b) { return a + b; }
inline int go() { auto f = bind(add, 1, placeholders::_1); return f(2); }
