#pragma once
template <class T> struct S { int f() { return 1; } int g(); };
template <class T> int S<T>::g() { return 1; }
