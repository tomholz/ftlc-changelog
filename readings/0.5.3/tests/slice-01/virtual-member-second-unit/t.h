#pragma once
struct I { virtual int v() = 0; virtual ~I() {} };
template <class T> struct D : I { D(); int v() override; };
template <class T> D<T>::D() {}
template <class T> int D<T>::v() { return sizeof(T); }
