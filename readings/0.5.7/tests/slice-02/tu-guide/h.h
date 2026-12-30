#pragma once
template <class T> struct Box { T v; Box(T a, T = {}) : v(a) {} template <class U> Box(U*) : v() {} };
