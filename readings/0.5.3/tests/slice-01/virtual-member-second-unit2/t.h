#pragma once
struct I { virtual int v() = 0; virtual ~I() {} };
template <class T> struct D : I { int v() override; int k = 1; };
struct H { D<char> d; };
template <class T> int D<T>::v() { return sizeof(T); }
