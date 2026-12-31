#pragma once
template <class T> int count(T) { static int n = 0; return ++n; }
static int next() { return count([] {}); }
static int next2() { struct S {}; return count(S{}); }
int other();
