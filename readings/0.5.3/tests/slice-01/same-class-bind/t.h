#pragma once
#include <functional>
using namespace std;
struct B { static int add(int a, int b) { return a + b; } int go() { auto f = bind(add, 1, placeholders::_1); return f(2); } };
