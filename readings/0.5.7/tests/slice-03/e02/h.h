#pragma once
const auto next = [n = 0]() mutable { return ++n; };
const auto tick = [] { static int n = 0; return ++n; };
int bump_a();
