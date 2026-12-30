#pragma once
template <class T> struct S { int f() { return 1; } int g(); static int h() { return 1; } };
template <class T> int S<T>::g() { return 1; }
template <> int S<int>::f();
template <> int S<int>::g();
template <> int S<int>::h();
