#pragma once
struct S { template <class T> int f(T); };
template <> int S::f<int>(int);
